// Empacotamento de códigos de CODE_WIDTH bits, do bit mais significativo (MSB first).
#pragma once
#include "byte_io.hpp"

namespace lzw {

class BitWriter {
public:
    explicit BitWriter(ByteWriter& out) : out_(out) {}

    void write(std::uint32_t code) {
        acc_ = (acc_ << CODE_WIDTH) | code;
        bits_ += CODE_WIDTH;
        while (bits_ >= 8) {
            bits_ -= 8;
            out_.put(static_cast<std::uint8_t>(acc_ >> bits_));
        }
        acc_ &= (1u << bits_) - 1u;  // mantém só os bits pendentes
    }

    // Completa o último byte com zeros.
    void finish() {
        if (bits_ > 0) out_.put(static_cast<std::uint8_t>(acc_ << (8 - bits_)));
        acc_ = 0;
        bits_ = 0;
    }

private:
    ByteWriter& out_;
    std::uint32_t acc_ = 0;
    int bits_ = 0;
};

class BitReader {
public:
    explicit BitReader(ByteReader& in) : in_(in) {}

    // Retorna false se não restam bits suficientes para um código.
    bool read(std::uint32_t& code) {
        while (bits_ < CODE_WIDTH) {
            std::uint8_t byte;
            if (!in_.get(byte)) return false;
            acc_ = (acc_ << 8) | byte;
            bits_ += 8;
        }
        bits_ -= CODE_WIDTH;
        code = acc_ >> bits_;
        acc_ &= (1u << bits_) - 1u;
        return true;
    }

    // Verdadeiro se só resta preenchimento válido: menos de 8 bits, todos zero.
    bool onlyPaddingLeft() {
        std::uint8_t extra;
        return bits_ < 8 && acc_ == 0 && !in_.get(extra);
    }

private:
    ByteReader& in_;
    std::uint32_t acc_ = 0;
    int bits_ = 0;
};

}  // namespace lzw
