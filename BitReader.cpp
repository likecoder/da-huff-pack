#include "BitReader.h"
#include <stdexcept>

BitReader::BitReader(const std::string& filePath) : buffer(0), bitCount(8), eofReached(false) {
    file.open(filePath, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("无法打开输入文件: " + filePath);
    }
}

bool BitReader::readBit() {
    if (bitCount == 8) {
        // 缓冲区已空，读取新的字节
        file.read(reinterpret_cast<char*>(&buffer), sizeof(buffer));
        if (file.eof()) {
            eofReached = true;
            throw std::runtime_error("文件已到达末尾");
        }
        bitCount = 0;
    }

    // 读取一位
    bool bit = (buffer & (1 << (7 - bitCount))) != 0;
    bitCount++;
    return bit;
}

uint8_t BitReader::readByte() {
    if (bitCount == 8) {
        // 缓冲区已空，直接读取
        uint8_t byte;
        file.read(reinterpret_cast<char*>(&byte), sizeof(byte));
        if (file.eof()) {
            eofReached = true;
            throw std::runtime_error("文件已到达末尾");
        }
        return byte;
    } else {
        // 从缓冲区读取剩余位
        uint8_t byte = buffer << bitCount;
        int remainingBits = 8 - bitCount;
        
        // 读取新的字节
        uint8_t nextByte;
        file.read(reinterpret_cast<char*>(&nextByte), sizeof(nextByte));
        if (file.eof()) {
            eofReached = true;
            throw std::runtime_error("文件已到达末尾");
        }
        
        byte |= nextByte >> remainingBits;
        buffer = nextByte;
        
        return byte;
    }
}

std::string BitReader::readBits(int count) {
    std::string bits;
    bits.reserve(count);
    
    for (int i = 0; i < count; ++i) {
        bits += readBit() ? '1' : '0';
    }
    
    return bits;
}

bool BitReader::isEof() const {
    return eofReached && bitCount == 8;
}

void BitReader::close() {
    if (file.is_open()) {
        file.close();
    }
}
