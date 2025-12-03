#pragma once
#include <fstream>
#include <string>
#include <cstdint>

class BitReader {
private:
    std::ifstream file;
    uint8_t buffer; // 位缓冲区
    int bitCount;   // 缓冲区中已读取的位数
    bool eofReached; // 是否已到达文件末尾

public:
    BitReader(const std::string& filePath);
    ~BitReader() = default;

    // 读取单个位
    bool readBit();

    // 读取一个字节（8位）
    uint8_t readByte();

    // 读取指定数量的位
    std::string readBits(int count);

    // 检查是否已到达文件末尾
    bool isEof() const;

    // 关闭文件
    void close();
};
