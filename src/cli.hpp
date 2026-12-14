// Interpretação da linha de comando e abertura dos arquivos.
#pragma once
#include <string>

namespace lzw {

enum class Mode { Compress, Decompress };

struct Options {
    Mode mode = Mode::Compress;
    bool debug = false;
    std::string input, output;
};

Options parseArgs(int argc, char* argv[]);
void execute(const Options& options);

}  // namespace lzw
