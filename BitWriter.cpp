#include "BitWriter.h"
#include <stdexcept>

BitWriter::BitWriter(const std::string& filePath) : buffer(0), bitCount(0) {
    file.open(filePath, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("无法打开输出文件: " + filePath);
    }
}

BitWriter::~BitWriter() {
    flush();
    close();
}

void BitWriter::writeBit(bool bit) {
    // 将位写入缓冲区
    buffer |= (bit ? 1 : 0) << (7 - bitCount);
    bitCount++;

    // 如果缓冲区已满，写入文件
    if (bitCount == 8) {
        file.write(reinterpret_cast<const char*>(&buffer), sizeof(buffer));
        buffer = 0;
        bitCount = 0;
    }
}

void BitWriter::writeByte(uint8_t byte) {
    // 如果缓冲区为空，直接写入
    if (bitCount == 0) {
        file.write(reinterpret_cast<const char*>(&byte), sizeof(byte));
    } else {
        // 否则先写入缓冲区剩余空间
        int remainingBits = 8 - bitCount;
        buffer |= (byte >> bitCount);
        file.write(reinterpret_cast<const char*>(&buffer), sizeof(buffer));
        
        // 写入剩余的位到缓冲区
        buffer = byte << remainingBits;
    }
}

void BitWriter::writeBits(const std::string& bits) {
    for (char c : bits) {
        if (c == '0' || c == '1') {
            writeBit(c == '1');
        } else {
            throw std::invalid_argument("无效的位字符: " + std::string(1, c));
        }
    }
}

void BitWriter::flush() {
    if (bitCount > 0) {
        file.write(reinterpret_cast<const char*>(&buffer), sizeof(buffer));
        buffer = 0;
        bitCount = 0;
    }
}

void BitWriter::close() {
    if (file.is_open()) {
        file.close();
    }
}
