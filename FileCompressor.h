#pragma once
#include <string>
#include <cstdint>
#include "HuffmanTree.h"
#include "BitWriter.h"

class FileCompressor {
private:
    static const uint32_t MAGIC_NUMBER = 0x48554646; // "HUFF"魔数

    // 写入文件头（魔数 + 频率表）
    void writeHeader(BitWriter& writer, const std::vector<uint64_t>& frequencyTable);

    // 显示压缩进度
    void showProgress(uint64_t bytesProcessed, uint64_t totalBytes);

public:
    // 压缩文件
    void compress(const std::string& inputFilePath, const std::string& outputFilePath);
};
