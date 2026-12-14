#include <exception>
#include <iostream>
#include "cli.hpp"

int main(int argc, char* argv[]) {
    std::ios::sync_with_stdio(false);
    try {
        lzw::execute(lzw::parseArgs(argc, argv));
    } catch (const std::exception& e) {
        std::cerr << "erro: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
