// Rastro do modo --debug.
#pragma once
#include <cstdint>
#include <ostream>
#include <string>

namespace lzw {

class Tracer {
public:
    explicit Tracer(std::ostream& out) : out_(out) {}

    // action: "emite" (compressão) ou "lê" (descompressão).
    void step(const std::string& text, const char* action, std::uint32_t code);
    // text: sequência completa da nova entrada (prefixo + sufixo).
    void entry(std::uint32_t index, std::uint32_t prefix, const std::string& text);
    void reset();
    void note(const char* message);

private:
    static std::string escape(const std::string& raw);

    std::ostream& out_;
    std::uint64_t steps_ = 0;
};

}  // namespace lzw
