#include "format.hpp"
#include <cstring>
#include "common.hpp"

namespace lzw {
namespace {

// magic(4) | versão(1) | largura(1) | política(1) | tamanho original(8, little-endian)
constexpr std::size_t HEADER_SIZE  = 15;
constexpr char        MAGIC[4]     = {'L', 'Z', 'W', '1'};
constexpr char        VERSION      = 1;
constexpr char        POLICY_RESET = 1;

}  // namespace

void writeHeader(std::ostream& out, std::uint64_t originalSize) {
    char h[HEADER_SIZE];
    std::memcpy(h, MAGIC, 4);
    h[4] = VERSION;
    h[5] = CODE_WIDTH;
    h[6] = POLICY_RESET;
    for (int i = 0; i < 8; ++i)
        h[7 + i] = static_cast<char>((originalSize >> (8 * i)) & 0xFF);
    if (!out.write(h, HEADER_SIZE)) throw Error("falha ao gravar o cabeçalho");
}

std::uint64_t readHeader(std::istream& in) {
    char h[HEADER_SIZE];
    if (!in.read(h, HEADER_SIZE)) throw Error("arquivo malformado: cabeçalho incompleto");
    if (std::memcmp(h, MAGIC, 4) != 0) throw Error("arquivo malformado: identificador inválido");
    if (h[4] != VERSION || h[5] != CODE_WIDTH || h[6] != POLICY_RESET)
        throw Error("arquivo malformado: versão ou parâmetros não suportados");
    std::uint64_t size = 0;
    for (int i = 0; i < 8; ++i)
        size |= static_cast<std::uint64_t>(static_cast<std::uint8_t>(h[7 + i])) << (8 * i);
    return size;
}

}  // namespace lzw
