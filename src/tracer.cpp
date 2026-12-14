#include "tracer.hpp"

namespace lzw {

// Mostra bytes não imprimíveis como \xHH.
std::string Tracer::escape(const std::string& raw) {
    static const char HEX[] = "0123456789ABCDEF";
    std::string s;
    for (unsigned char c : raw) {
        if (c == '\\' || c == '"' || c == '\'') {
            s += '\\';
            s += static_cast<char>(c);
        } else if (c >= 32 && c < 127) {
            s += static_cast<char>(c);
        } else {
            s += "\\x";
            s += HEX[c >> 4];
            s += HEX[c & 15];
        }
    }
    return s;
}

void Tracer::step(const std::string& text, const char* action, std::uint32_t code) {
    out_ << "passo " << ++steps_ << ": string=\"" << escape(text) << "\" " << action << ' '
         << code << '\n';
}

void Tracer::entry(std::uint32_t index, std::uint32_t prefix, const std::string& text) {
    out_ << "  nova entrada " << index << " = (" << prefix << ", '"
         << escape(text.substr(text.size() - 1)) << "') \"" << escape(text) << "\"\n";
}

void Tracer::reset() { out_ << "  dicionário cheio: reset (restam as raízes 0..255)\n"; }

void Tracer::note(const char* message) { out_ << message << '\n'; }

}  // namespace lzw
