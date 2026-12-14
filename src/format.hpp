// Cabeçalho do arquivo comprimido.
#pragma once
#include <cstdint>
#include <istream>
#include <ostream>

namespace lzw {

void writeHeader(std::ostream& out, std::uint64_t originalSize);

// Valida o cabeçalho e retorna o tamanho original.
std::uint64_t readHeader(std::istream& in);

}  // namespace lzw
