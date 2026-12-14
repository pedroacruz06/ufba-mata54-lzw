// Dicionário do compressor: tabela hash própria com endereçamento aberto.
// Chave: (código do prefixo, byte sufixo). Colisões: sondagem linear.
#pragma once
#include <array>
#include "common.hpp"

namespace lzw {

class EncoderDict {
public:
    static constexpr int NOT_FOUND = -1;

    EncoderDict() { reset(); }

    // Mantém apenas as raízes, que são implícitas (código == byte).
    void reset() {
        keys_.fill(EMPTY);
        next_ = FIRST_CODE;
    }

    bool full() const { return next_ == MAX_CODES; }

    // Procura (prefix, byte). Se não achar, guarda em `slot` a posição livre.
    int find(std::uint32_t prefix, std::uint8_t byte, std::uint32_t& slot) const {
        const std::uint32_t key = makeKey(prefix, byte);
        std::uint32_t i = hash(key);
        while (keys_[i] != EMPTY) {
            if (keys_[i] == key) return codes_[i];
            i = (i + 1) & MASK;
        }
        slot = i;
        return NOT_FOUND;
    }

    // Insere na posição devolvida pela última busca sem sucesso. Exige !full().
    std::uint32_t add(std::uint32_t prefix, std::uint8_t byte, std::uint32_t slot) {
        keys_[slot] = makeKey(prefix, byte);
        codes_[slot] = static_cast<std::uint16_t>(next_);
        return next_++;
    }

private:
    static constexpr int           TABLE_BITS = 14;  // 16384 posições, carga < 25%
    static constexpr std::uint32_t TABLE_SIZE = 1u << TABLE_BITS;
    static constexpr std::uint32_t MASK       = TABLE_SIZE - 1;
    static constexpr std::uint32_t EMPTY      = 0xFFFFFFFFu;

    static std::uint32_t makeKey(std::uint32_t prefix, std::uint8_t byte) {
        return (prefix << 8) | byte;
    }
    // Dispersão multiplicativa (constante de Knuth).
    static std::uint32_t hash(std::uint32_t key) {
        return (key * 2654435761u) >> (32 - TABLE_BITS);
    }

    std::array<std::uint32_t, TABLE_SIZE> keys_;
    std::array<std::uint16_t, TABLE_SIZE> codes_{};
    std::uint32_t next_ = FIRST_CODE;
};

}  // namespace lzw
