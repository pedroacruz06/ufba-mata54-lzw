#include "compressor.hpp"
#include <memory>
#include <string>
#include "bit_io.hpp"
#include "encoder_dict.hpp"
#include "format.hpp"

namespace lzw {
namespace {

// Trace é parâmetro de template: sem --debug o laço não tem custo extra.
template <bool Trace>
void run(std::istream& in, std::ostream& out, std::uint64_t size, Tracer* tracer) {
    writeHeader(out, size);

    auto reader = std::make_unique<ByteReader>(in);
    auto writer = std::make_unique<ByteWriter>(out);
    auto dict = std::make_unique<EncoderDict>();
    BitWriter bits(*writer);

    std::uint64_t consumed = 0;
    std::uint8_t byte;
    if (reader->get(byte)) {
        ++consumed;
        std::uint32_t w = byte;  // código da sequência atual
        std::string text;        // a própria sequência (só no debug)
        if constexpr (Trace) text.assign(1, static_cast<char>(byte));

        while (reader->get(byte)) {
            ++consumed;
            std::uint32_t slot = 0;
            const int found = dict->find(w, byte, slot);
            if (found != EncoderDict::NOT_FOUND) {
                w = static_cast<std::uint32_t>(found);
                if constexpr (Trace) text += static_cast<char>(byte);
                continue;
            }
            bits.write(w);
            if constexpr (Trace) tracer->step(text, "emite", w);
            if (dict->full()) {
                dict->reset();  // neste passo nada é inserido
                if constexpr (Trace) tracer->reset();
            } else {
                const std::uint32_t index = dict->add(w, byte, slot);
                if constexpr (Trace) tracer->entry(index, w, text + static_cast<char>(byte));
                (void)index;
            }
            w = byte;
            if constexpr (Trace) text.assign(1, static_cast<char>(byte));
        }
        bits.write(w);
        if constexpr (Trace) tracer->step(text, "emite", w);
    } else if constexpr (Trace) {
        tracer->note("entrada vazia: nenhum código emitido");
    }

    if (consumed != size) throw Error("o arquivo de entrada mudou durante a leitura");
    bits.finish();
    writer->flush();
}

}  // namespace

void compress(std::istream& in, std::ostream& out, std::uint64_t size, Tracer* tracer) {
    if (tracer) run<true>(in, out, size, tracer);
    else run<false>(in, out, size, tracer);
}

}  // namespace lzw
