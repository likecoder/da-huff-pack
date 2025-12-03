#include "huffman/bitstream.h"
#include <stdexcept>

namespace huffman {

BitWriter::BitWriter(const std::string& filename) {
    out_file_.open(filename, std::ios::binary | std::ios::out);
    if (!out_file_.is_open()) {
        throw std::runtime_error("无法打开输出文件: " + filename);
    }
}

BitWriter::~BitWriter() {
    flush();
}

void BitWriter::write_bit(bool bit) {
    buffer_ = (buffer_ << 1) | (bit ? 1 : 0);
    bits_in_buffer_++;

    if (bits_in_buffer_ == 8) {
        out_file_.put(static_cast<char>(buffer_));
        buffer_ = 0;
        bits_in_buffer_ = 0;
    }
}

void BitWriter::write_bits(uint64_t data, int num_bits) {
    if (num_bits < 0 || num_bits > 64) {
        throw std::invalid_argument("num_bits必须在0到64之间");
    }

    for (int i = num_bits - 1; i >= 0; --i) {
        bool bit = (data >> i) & 1;
        write_bit(bit);
    }
}

void BitWriter::write_byte(uint8_t byte) {
    if (bits_in_buffer_ == 0) {
        out_file_.put(static_cast<char>(byte));
    } else {
        write_bits(byte, 8);
    }
}

void BitWriter::flush() {
    if (bits_in_buffer_ > 0) {
        // 用0填充剩余的位
        buffer_ <<= (8 - bits_in_buffer_);
        out_file_.put(static_cast<char>(buffer_));
        buffer_ = 0;
        bits_in_buffer_ = 0;
    }
}

bool BitWriter::is_open() const {
    return out_file_.is_open();
}

// BitReader 实现
BitReader::BitReader(const std::string& filename) {
    in_file_.open(filename, std::ios::binary | std::ios::in);
    if (!in_file_.is_open()) {
        throw std::runtime_error("无法打开输入文件: " + filename);
    }
}

BitReader::~BitReader() {
    // 不需要额外操作，文件会自动关闭
}

bool BitReader::read_bit() {
    if (bits_in_buffer_ == 0) {
        char c;
        if (!in_file_.get(c)) {
            throw std::runtime_error("读取文件时到达末尾");
        }
        buffer_ = static_cast<uint8_t>(c);
        bits_in_buffer_ = 8;
    }

    bool bit = (buffer_ >> (bits_in_buffer_ - 1)) & 1;
    bits_in_buffer_--;
    return bit;
}

uint64_t BitReader::read_bits(int num_bits) {
    if (num_bits < 0 || num_bits > 64) {
        throw std::invalid_argument("num_bits必须在0到64之间");
    }

    uint64_t result = 0;
    for (int i = 0; i < num_bits; ++i) {
        result = (result << 1) | (read_bit() ? 1 : 0);
    }
    return result;
}

uint8_t BitReader::read_byte() {
    if (bits_in_buffer_ == 0) {
        char c;
        if (!in_file_.get(c)) {
            throw std::runtime_error("读取文件时到达末尾");
        }
        return static_cast<uint8_t>(c);
    } else {
        return static_cast<uint8_t>(read_bits(8));
    }
}

bool BitReader::eof() const {
    return in_file_.eof() && bits_in_buffer_ == 0;
}

bool BitReader::is_open() const {
    return in_file_.is_open();
}

} // namespace huffman