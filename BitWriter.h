#pragma once
#include <fstream>
#include <string>
#include <cstdint>

class BitWriter {
private:
    std::ofstream file;
    uint8_t buffer; // 位缓冲区
    int bitCount;   // 缓冲区中已写入的位数

public:
    BitWriter(const std::string& filePath);
    ~BitWriter();

    // 写入单个位
    void writeBit(bool bit);

    // 写入一个字节（8位）
    void writeByte(uint8_t byte);

    // 写入一个字符串形式的位序列
    void writeBits(const std::string& bits);

    // 刷新缓冲区，将剩余的位写入文件
    void flush();

    // 关闭文件
    void close();
};
