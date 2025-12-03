#pragma once

#include <fstream>

class BitReader {
public:
    explicit BitReader(const std::string& filename);
    ~BitReader() = default;

    BitReader(const BitReader&) = delete;
    BitReader& operator=(const BitReader&) = delete;

    BitReader(BitReader&&) noexcept;
    BitReader& operator=(BitReader&&) noexcept;

    bool ReadBit();
    unsigned char ReadByte();
    bool HasMoreBits() const;

private:
    void FillBuffer();

    std::ifstream in_file_;
    unsigned char buffer_;
    int bit_position_;
    bool eof_;
};
