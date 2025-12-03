#pragma once

#include <fstream>
#include <cstdint>

namespace huffman {

// 位写入器类：处理位级别的写入操作
class BitWriter {
private:
    std::ofstream out_file_;
    uint8_t buffer_ = 0;
    int bits_in_buffer_ = 0;

public:
    BitWriter(const std::string& filename);
    ~BitWriter();

    // 写入单个位
    void write_bit(bool bit);
    // 写入多个位（最多64位）
    void write_bits(uint64_t data, int num_bits);
    // 写入一个字节
    void write_byte(uint8_t byte);
    // 刷新缓冲区，将剩余的位写入文件
    void flush();
    // 检查文件是否成功打开
    bool is_open() const;
};

// 位读取器类：处理位级别的读取操作
class BitReader {
private:
    std::ifstream in_file_;
    uint8_t buffer_ = 0;
    int bits_in_buffer_ = 0;

public:
    BitReader(const std::string& filename);
    ~BitReader();

    // 读取单个位
    bool read_bit();
    // 读取多个位（最多64位）
    uint64_t read_bits(int num_bits);
    // 读取一个字节
    uint8_t read_byte();
    // 检查是否到达文件末尾
    bool eof() const;
    // 检查文件是否成功打开
    bool is_open() const;
};

} // namespace huffman