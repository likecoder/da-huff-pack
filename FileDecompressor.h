#pragma once
#include <string>
#include <cstdint>
#include "HuffmanTree.h"
#include "BitReader.h"

class FileDecompressor {
private:
    static const uint32_t MAGIC_NUMBER = 0x48554646; // "HUFF"魔数

    // 读取文件头（魔数 + 频率表）
    std::vector<uint64_t> readHeader(BitReader& reader);

    // 显示解压进度
    void showProgress(uint64_t bytesProcessed, uint64_t totalBytes);

public:
    // 解压文件
    void decompress(const std::string& inputFilePath, const std::string& outputFilePath);
};
