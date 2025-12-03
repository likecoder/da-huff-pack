#pragma once
#include <string>
#include <vector>

struct CommandLineArgs {
    enum Mode { COMPRESS, DECOMPRESS, UNKNOWN };
    Mode mode = UNKNOWN;
    std::string inputFilePath;
    std::string outputFilePath;
    bool help = false;
};

class CommandLineParser {
private:
    // 显示帮助信息
    static void showHelp();

public:
    // 解析命令行参数
    static CommandLineArgs parse(int argc, char* argv[]);
};
