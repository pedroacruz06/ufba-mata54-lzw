#include "decompressor.hpp"
#include <array>
#include <memory>
#include <string>
#include "bit_io.hpp"
#include "decoder_dict.hpp"
#include "format.hpp"

namespace lzw {

void decompress(std::istream& in, std::ostream& out, Tracer* tracer) {
    std::uint64_t remaining = readHeader(in);

    auto reader = std::make_unique<ByteReader>(in);
    auto writer = std::make_unique<ByteWriter>(out);
    auto dict = std::make_unique<DecoderDict>();
    BitReader bits(*reader);
    std::array<std::uint8_t, MAX_CODES> sequence;  // nenhuma entrada é maior que isto

    auto textOf = [&](std::uint32_t code) {
        std::string s(dict->length(code), '\0');
        dict->expand(code, reinterpret_cast<std::uint8_t*>(&s[0]));
        return s;
    };

    if (tracer && remaining == 0) tracer->note("arquivo original vazio: nenhum código a ler");

    bool hasPrev = false;
    std::uint32_t prev = 0;
    while (remaining > 0) {
        std::uint32_t code;
        if (!bits.read(code)) throw Error("arquivo malformado: dados truncados");

        // O codificador reiniciou o dicionário logo após emitir `prev`.
        if (hasPrev && dict->full()) {
            dict->reset();
            hasPrev = false;
            if (tracer) tracer->reset();
        }

        std::uint32_t added = 0;  // 0 = nenhuma entrada criada neste passo
        if (!hasPrev) {
            if (code >= FIRST_CODE) throw Error("arquivo malformado: código inválido");
        } else {
            if (code > dict->size()) throw Error("arquivo malformado: código inválido");
            // KwKwK: o código lido é exatamente a entrada que será criada agora.
            const std::uint8_t first = dict->firstByte(code == dict->size() ? prev : code);
            added = dict->size();
            dict->add(prev, first);
        }

        const std::uint32_t length = dict->length(code);
        if (length > remaining) throw Error("arquivo malformado: dados além do tamanho original");
        dict->expand(code, sequence.data());
        for (std::uint32_t i = 0; i < length; ++i) writer->put(sequence[i]);
        remaining -= length;

        if (tracer) {
            tracer->step(textOf(code), "lê", code);
            if (added) tracer->entry(added, prev, textOf(added));
        }
        prev = code;
        hasPrev = true;
    }

    if (!bits.onlyPaddingLeft()) throw Error("arquivo malformado: dados excedentes no final");
    writer->flush();
}

}  // namespace lzw
