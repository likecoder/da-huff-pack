#include <iostream>
#include <string>
#include <vector>
#include "huffman/fileprocessor.h"

void show_help() {
    std::cout << "哈夫曼编码与解码工具" << std::endl;
    std::cout << "用法: huffman [选项] 输入文件 输出文件" << std::endl;
    std::cout << std::endl;
    std::cout << "选项:" << std::endl;
    std::cout << "  -c, --compress   压缩模式（默认）" << std::endl;
    std::cout << "  -d, --decompress 解压模式" << std::endl;
    std::cout << "  -h, --help      显示帮助信息" << std::endl;
    std::cout << "  -v, --version   显示版本信息" << std::endl;
    std::cout << std::endl;
    std::cout << "示例:" << std::endl;
    std::cout << "  huffman -c input.txt output.huf  压缩文件" << std::endl;
    std::cout << "  huffman -d input.huf output.txt  解压文件" << std::endl;
}

void show_version() {
    std::cout << "哈夫曼编码工具 v1.0.0" << std::endl;
    std::cout << "遵循现代C++标准的高效文件压缩工具" << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        show_help();
        return 1;
    }

    std::vector<std::string> args(argv + 1, argv + argc);
    bool compress_mode = true;
    std::string input_filename;
    std::string output_filename;

    // 解析命令行参数
    for (size_t i = 0; i < args.size(); ++i) {
        if (args[i] == "-h" || args[i] == "--help") {
            show_help();
            return 0;
        } else if (args[i] == "-v" || args[i] == "--version") {
            show_version();
            return 0;
        } else if (args[i] == "-c" || args[i] == "--compress") {
            compress_mode = true;
        } else if (args[i] == "-d" || args[i] == "--decompress") {
            compress_mode = false;
        } else if (input_filename.empty()) {
            input_filename = args[i];
        } else if (output_filename.empty()) {
            output_filename = args[i];
        } else {
            std::cerr << "错误: 过多的命令行参数" << std::endl;
            show_help();
            return 1;
        }
    }

    if (input_filename.empty() || output_filename.empty()) {
        std::cerr << "错误: 必须指定输入和输出文件" << std::endl;
        show_help();
        return 1;
    }

    // 执行压缩或解压
    if (compress_mode) {
        std::cout << "正在压缩文件: " << input_filename << " -> " << output_filename << std::endl;
        if (!huffman::FileProcessor::compress(input_filename, output_filename)) {
            return 1;
        }
    } else {
        std::cout << "正在解压文件: " << input_filename << " -> " << output_filename << std::endl;
        if (!huffman::FileProcessor::decompress(input_filename, output_filename)) {
            return 1;
        }
    }

    return 0;
}