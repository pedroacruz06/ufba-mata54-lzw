// Dicionário do descompressor: vetores indexados diretamente pelo código.
#pragma once
#include <array>
#include "common.hpp"

namespace lzw {

class DecoderDict {
public:
    DecoderDict() {
        for (std::uint32_t c = 0; c < FIRST_CODE; ++c) {
            suffix_[c] = first_[c] = static_cast<std::uint8_t>(c);
            length_[c] = 1;
        }
    }

    void reset() { next_ = FIRST_CODE; }
    bool full() const { return next_ == MAX_CODES; }
    std::uint32_t size() const { return next_; }
    std::uint8_t firstByte(std::uint32_t code) const { return first_[code]; }
    std::uint32_t length(std::uint32_t code) const { return length_[code]; }

    // Exige !full() e prefix < size().
    void add(std::uint32_t prefix, std::uint8_t byte) {
        prefix_[next_] = static_cast<std::uint16_t>(prefix);
        suffix_[next_] = byte;
        first_[next_] = first_[prefix];
        length_[next_] = static_cast<std::uint16_t>(length_[prefix] + 1);
        ++next_;
    }

    // Escreve a sequência de `code` em dest[0 .. length(code)), de trás para frente.
    void expand(std::uint32_t code, std::uint8_t* dest) const {
        for (std::uint32_t i = length_[code]; i-- > 1; code = prefix_[code])
            dest[i] = suffix_[code];
        dest[0] = suffix_[code];
    }

private:
    std::array<std::uint16_t, MAX_CODES> prefix_{}, length_{};
    std::array<std::uint8_t, MAX_CODES> suffix_{}, first_{};
    std::uint32_t next_ = FIRST_CODE;
};

}  // namespace lzw
