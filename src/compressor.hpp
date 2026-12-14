#pragma once
#include <cstdint>
#include <istream>
#include <ostream>
#include "tracer.hpp"

namespace lzw {

// Comprime `in` (com `size` bytes) em `out`. `tracer` nulo desativa o rastro.
void compress(std::istream& in, std::ostream& out, std::uint64_t size, Tracer* tracer);

}  // namespace lzw
