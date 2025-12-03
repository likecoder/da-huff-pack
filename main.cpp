#include <iostream>
#include "CommandLineParser.h"
#include "FileCompressor.h"
#include "FileDecompressor.h"

int main(int argc, char* argv[]) {
    try {
        // 解析命令行参数
        CommandLineArgs args = CommandLineParser::parse(argc, argv);
        
        if (args.help) {
            return 0;
        }

        if (args.mode == CommandLineArgs::UNKNOWN) {
            return 1;
        }

        if (args.inputFilePath.empty() || args.outputFilePath.empty()) {
            std::cerr << "错误: 输入文件和输出文件路径不能为空\n";
            return 1;
        }

        // 执行压缩或解压操作
        if (args.mode == CommandLineArgs::COMPRESS) {
            FileCompressor compressor;
            compressor.compress(args.inputFilePath, args.outputFilePath);
        } else if (args.mode == CommandLineArgs::DECOMPRESS) {
            FileDecompressor decompressor;
            decompressor.decompress(args.inputFilePath, args.outputFilePath);
        }

        return 0;

    } catch (const std::exception& e) {
        std::cerr << "程序错误: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "程序发生未知错误" << std::endl;
        return 1;
    }
}
