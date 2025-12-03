#include "BitReader.h"
#include <stdexcept>

BitReader::BitReader(const std::string& filename)
    : in_file_(filename, std::ios::binary), buffer_(0), bit_position_(8), eof_(false) {
    if (!in_file_) {
        throw std::runtime_error("Failed to open file for reading: " + filename);
    }
}

BitReader::BitReader(BitReader&& other) noexcept
    : in_file_(std::move(other.in_file_)),
      buffer_(other.buffer_),
      bit_position_(other.bit_position_),
      eof_(other.eof_) {
    other.buffer_ = 0;
    other.bit_position_ = 8;
    other.eof_ = true;
}

BitReader& BitReader::operator=(BitReader&& other) noexcept {
    if (this != &other) {
        in_file_ = std::move(other.in_file_);
        buffer_ = other.buffer_;
        bit_position_ = other.bit_position_;
        eof_ = other.eof_;
        other.buffer_ = 0;
        other.bit_position_ = 8;
        other.eof_ = true;
    }
    return *this;
}

bool BitReader::ReadBit() {
    if (bit_position_ == 8) {
        FillBuffer();
    }

    if (eof_) {
        throw std::runtime_error("Attempt to read past end of file");
    }

    bool bit = (buffer_ >> (7 - bit_position_)) & 1;
    bit_position_++;
    return bit;
}

unsigned char BitReader::ReadByte() {
    if (bit_position_ == 0) {
        unsigned char byte;
        in_file_.read(reinterpret_cast<char*>(&byte), 1);
        if (in_file_.eof()) {
            eof_ = true;
            throw std::runtime_error("Attempt to read past end of file");
        }
        return byte;
    } else {
        unsigned char byte = 0;
        for (int i = 7; i >= 0; i--) {
            if (ReadBit()) {
                byte |= (1 << i);
            }
        }
        return byte;
    }
}

bool BitReader::HasMoreBits() const {
    return !eof_ || bit_position_ < 8;
}

void BitReader::FillBuffer() {
    if (eof_) {
        return;
    }

    in_file_.read(reinterpret_cast<char*>(&buffer_), 1);
    if (in_file_.eof()) {
        eof_ = true;
    } else {
        bit_position_ = 0;
    }
}
