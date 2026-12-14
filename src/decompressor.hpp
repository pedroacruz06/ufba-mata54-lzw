#pragma once
#include <istream>
#include <ostream>
#include "tracer.hpp"

namespace lzw {

// Restaura os dados originais; lança Error se a entrada for malformada.
void decompress(std::istream& in, std::ostream& out, Tracer* tracer);

}  // namespace lzw
