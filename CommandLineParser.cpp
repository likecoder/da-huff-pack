#include "CommandLineParser.h"
#include <iostream>
#include <algorithm>

void CommandLineParser::showHelp() {
    std::cout << "哈夫曼编码与解码工具\n";
    std::cout << "用法:\n";
    std::cout << "  huff-pack -c <输入文件> <输出文件>  # 压缩文件\n";
    std::cout << "  huff-pack -d <输入文件> <输出文件>  # 解压文件\n";
    std::cout << "  huff-pack -h                        # 显示帮助信息\n\n";
    std::cout << "选项:\n";
    std::cout << "  -c, --compress   压缩模式\n";
    std::cout << "  -d, --decompress 解压模式\n";
    std::cout << "  -h, --help       显示此帮助信息\n";
    std::cout << "  -v, --version    显示版本信息\n\n";
    std::cout << "示例:\n";
    std::cout << "  huff-pack -c input.txt output.huff  # 将input.txt压缩为output.huff\n";
    std::cout << "  huff-pack -d output.huff input.txt  # 将output.huff解压为input.txt\n";
}

CommandLineArgs CommandLineParser::parse(int argc, char* argv[]) {
    CommandLineArgs args;

    if (argc == 1) {
        showHelp();
        args.help = true;
        return args;
    }

    std::vector<std::string> arguments(argv + 1, argv + argc);

    for (size_t i = 0; i < arguments.size(); ++i) {
        std::string arg = arguments[i];

        if (arg == "-h" || arg == "--help") {
            showHelp();
            args.help = true;
            return args;
        } else if (arg == "-v" || arg == "--version") {
            std::cout << "哈夫曼编码与解码工具 v1.0\n";
            args.help = true;
            return args;
        } else if (arg == "-c" || arg == "--compress") {
            args.mode = CommandLineArgs::COMPRESS;
            if (i + 2 >= arguments.size()) {
                std::cerr << "错误: 压缩模式需要输入文件和输出文件参数\n";
                showHelp();
                args.mode = CommandLineArgs::UNKNOWN;
                return args;
            }
            args.inputFilePath = arguments[i + 1];
            args.outputFilePath = arguments[i + 2];
            i += 2;
        } else if (arg == "-d" || arg == "--decompress") {
            args.mode = CommandLineArgs::DECOMPRESS;
            if (i + 2 >= arguments.size()) {
                std::cerr << "错误: 解压模式需要输入文件和输出文件参数\n";
                showHelp();
                args.mode = CommandLineArgs::UNKNOWN;
                return args;
            }
            args.inputFilePath = arguments[i + 1];
            args.outputFilePath = arguments[i + 2];
            i += 2;
        } else {
            std::cerr << "错误: 未知参数: " << arg << "\n";
            showHelp();
            args.mode = CommandLineArgs::UNKNOWN;
            return args;
        }
    }

    return args;
}
