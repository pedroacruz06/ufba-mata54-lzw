// Leitura e escrita de bytes com buffer próprio.
#pragma once
#include <array>
#include <istream>
#include <ostream>
#include "common.hpp"

namespace lzw {

class ByteReader {
public:
    explicit ByteReader(std::istream& in) : in_(in) {}

    // Retorna false no fim do arquivo.
    bool get(std::uint8_t& byte) {
        if (pos_ == len_ && !refill()) return false;
        byte = static_cast<std::uint8_t>(buf_[pos_++]);
        return true;
    }

private:
    bool refill() {
        in_.read(buf_.data(), static_cast<std::streamsize>(buf_.size()));
        if (in_.bad()) throw Error("falha ao ler o arquivo de entrada");
        len_ = static_cast<std::size_t>(in_.gcount());
        pos_ = 0;
        return len_ > 0;
    }

    std::istream& in_;
    std::array<char, IO_BLOCK> buf_;
    std::size_t pos_ = 0, len_ = 0;
};

class ByteWriter {
public:
    explicit ByteWriter(std::ostream& out) : out_(out) {}

    void put(std::uint8_t byte) {
        if (len_ == buf_.size()) flush();
        buf_[len_++] = static_cast<char>(byte);
    }

    // Deve ser chamado ao final (o destrutor não grava, para não ocultar erros).
    void flush() {
        out_.write(buf_.data(), static_cast<std::streamsize>(len_));
        if (!out_) throw Error("falha ao gravar o arquivo de saída");
        len_ = 0;
    }

private:
    std::ostream& out_;
    std::array<char, IO_BLOCK> buf_;
    std::size_t len_ = 0;
};

}  // namespace lzw
