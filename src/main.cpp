#include "Translator.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

static void printUsage(const char* prog) {
    std::cerr << "Usage: " << prog
              << " --input <file.conf> --output <file.json>\n";
}

int main(int argc, char* argv[]) {
    std::string inputPath, outputPath;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--input" && i + 1 < argc) {
            inputPath = argv[++i];
        } else if (arg == "--output" && i + 1 < argc) {
            outputPath = argv[++i];
        } else if (arg == "--help" || arg == "-h") {
            printUsage(argv[0]);
            return 0;
        } else {
            std::cerr << "Unknown argument: " << arg << "\n";
            printUsage(argv[0]);
            return 1;
        }
    }

    if (inputPath.empty() || outputPath.empty()) {
        printUsage(argv[0]);
        return 1;
    }

    std::ifstream in(inputPath);
    if (!in) {
        std::cerr << "Cannot open input file: " << inputPath << "\n";
        return 1;
    }
    std::stringstream buf;
    buf << in.rdbuf();

    Translator translator;
    auto result = translator.translate(buf.str());

    if (!result.ok) {
        std::cerr << "Translation error: " << result.error << "\n";
        return 2;
    }

    std::ofstream out(outputPath);
    if (!out) {
        std::cerr << "Cannot open output file: " << outputPath << "\n";
        return 1;
    }
    out << result.json << "\n";
    std::cout << "OK: " << inputPath << " -> " << outputPath << "\n";
    return 0;
}