#include "cli.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include "common.hpp"
#include "compressor.hpp"
#include "decompressor.hpp"
#include "format.hpp"

namespace fs = std::filesystem;

namespace lzw {

// Le os argumentos da chamada e verifica a forma. Retorna as opções de execução.
Options parseArgs(int argc, char* argv[]) {
    const char* usage = "uso: ./lzw_tool [--debug] <--com|--desc> <arquivo_entrada> <arquivo_saida>";
    
    Options o;
    int i = 1;
    if (i < argc && std::string(argv[i]) == "--debug") { //verifica se há argmento debug
        o.debug = true;
        ++i;
    }
    if (argc - i != 3) throw Error(usage);
    const std::string mode = argv[i];
    if (mode == "--com") o.mode = Mode::Compress;
    else if (mode == "--desc") o.mode = Mode::Decompress;
    else throw Error(usage);
    o.input = argv[i + 1];
    o.output = argv[i + 2];

    return o;
}

// Executa a compressão ou descompressão segundo as opções.
void execute(const Options& o) {
    std::error_code ec;
    if (!fs::is_regular_file(o.input, ec))
        throw Error("arquivo de entrada inexistente ou inválido: " + o.input);
    if (fs::equivalent(o.input, o.output, ec))
        throw Error("entrada e saída não podem ser o mesmo arquivo");

    std::ifstream in(o.input, std::ios::binary);
    if (!in) throw Error("não foi possível abrir: " + o.input);

    // Rejeita um cabeçalho inválido antes de sobrescrever a saída.
    if (o.mode == Mode::Decompress) {
        readHeader(in);
        in.seekg(0);
    }

    std::ofstream out(o.output, std::ios::binary | std::ios::trunc);
    if (!out) throw Error("não foi possível criar: " + o.output);

    Tracer tracer(std::cout);
    Tracer* trace = o.debug ? &tracer : nullptr;
    try {
        if (o.mode == Mode::Compress) compress(in, out, fs::file_size(o.input), trace);
        else decompress(in, out, trace);
        out.close();
        if (!out) throw Error("falha ao gravar: " + o.output);
    } catch (...) {
        // Não deixa uma saída parcial para trás.
        out.close();
        if (fs::is_regular_file(o.output, ec)) fs::remove(o.output, ec);
        throw;
    }
}

}  // namespace lzw
