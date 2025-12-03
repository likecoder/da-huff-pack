#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <stdexcept>
#include "HuffmanCompressor.h"
#include "HuffmanDecompressor.h"

void PrintUsage() {
    std::cout << "Huffman Compression Tool\n";
    std::cout << "Usage:\n";
    std::cout << "  huff -c <input_file> <output_file>  Compress input file to output file\n";
    std::cout << "  huff -d <input_file> <output_file>  Decompress input file to output file\n";
    std::cout << "  huff -h                                Show this help message\n";
}

void PrintStatistics(size_t original_size, size_t processed_size, 
                      const std::chrono::high_resolution_clock::time_point& start_time,
                      const std::chrono::high_resolution_clock::time_point& end_time) {
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    double compression_ratio = static_cast<double>(processed_size) / original_size * 100;

    std::cout << "\nStatistics:\n";
    std::cout << "  Original size:    " << original_size << " bytes\n";
    std::cout << "  Processed size:   " << processed_size << " bytes\n";
    std::cout << "  Compression ratio:" << compression_ratio << "%\n";
    std::cout << "  Total time:       " << duration.count() << " ms\n";
}

enum class Mode {
    Compress,
    Decompress,
    Help,
    Invalid
};

Mode ParseCommandLine(int argc, char* argv[], std::string& input_file, std::string& output_file) {
    if (argc < 2) {
        return Mode::Invalid;
    }

    std::string mode_str = argv[1];

    if (mode_str == "-h") {
        return Mode::Help;
    } else if (mode_str == "-c") {
        if (argc != 4) {
            return Mode::Invalid;
        }
        input_file = argv[2];
        output_file = argv[3];
        return Mode::Compress;
    } else if (mode_str == "-d") {
        if (argc != 4) {
            return Mode::Invalid;
        }
        input_file = argv[2];
        output_file = argv[3];
        return Mode::Decompress;
    } else {
        return Mode::Invalid;
    }
}

int main(int argc, char* argv[]) {
    std::string input_file;
    std::string output_file;

    Mode mode = ParseCommandLine(argc, argv, input_file, output_file);

    switch (mode) {
        case Mode::Help:
            PrintUsage();
            return 0;
        case Mode::Compress:
            try {
                auto start_time = std::chrono::high_resolution_clock::now();

                HuffmanCompressor compressor(input_file, output_file);
                compressor.Compress();

                auto end_time = std::chrono::high_resolution_clock::now();

                PrintStatistics(compressor.GetOriginalSize(), 
                                compressor.GetCompressedSize(), 
                                start_time, end_time);

                std::cout << "\nCompression completed successfully!\n";
            } catch (const std::exception& e) {
                std::cerr << "Error during compression: " << e.what() << std::endl;
                return 1;
            }
            break;
        case Mode::Decompress:
            try {
                auto start_time = std::chrono::high_resolution_clock::now();

                HuffmanDecompressor decompressor(input_file, output_file);
                decompressor.Decompress();

                auto end_time = std::chrono::high_resolution_clock::now();

                PrintStatistics(decompressor.GetDecompressedSize(), 
                                decompressor.GetCompressedSize(), 
                                start_time, end_time);

                std::cout << "\nDecompression completed successfully!\n";
            } catch (const std::exception& e) {
                std::cerr << "Error during decompression: " << e.what() << std::endl;
                return 1;
            }
            break;
        case Mode::Invalid:
            std::cerr << "Invalid command line arguments. Use -h for help.\n";
            PrintUsage();
            return 1;
    }

    return 0;
}
