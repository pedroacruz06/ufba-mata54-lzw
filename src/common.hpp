// Constantes e tipos compartilhados.
#pragma once
#include <cstdint>
#include <stdexcept>

namespace lzw {

constexpr int           CODE_WIDTH = 12;
constexpr std::uint32_t MAX_CODES  = 1u << CODE_WIDTH;  // 4096
constexpr std::uint32_t FIRST_CODE = 256;               // 0..255 são as raízes
constexpr std::size_t   IO_BLOCK   = 1u << 16;

// Erro previsto (entrada malformada, falha de E/S etc.).
struct Error : std::runtime_error {
    using std::runtime_error::runtime_error;
};

}  // namespace lzw
