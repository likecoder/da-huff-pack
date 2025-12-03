#include "BitWriter.h"
#include <stdexcept>

BitWriter::BitWriter(const std::string& filename)
    : out_file_(filename, std::ios::binary), buffer_(0), bit_position_(0), bytes_written_(0) {
    if (!out_file_) {
        throw std::runtime_error("Failed to open file for writing: " + filename);
    }
}

BitWriter::~BitWriter() {
    Flush();
}

BitWriter::BitWriter(BitWriter&& other) noexcept
    : out_file_(std::move(other.out_file_)),
      buffer_(other.buffer_),
      bit_position_(other.bit_position_),
      bytes_written_(other.bytes_written_) {
    other.buffer_ = 0;
    other.bit_position_ = 0;
    other.bytes_written_ = 0;
}

BitWriter& BitWriter::operator=(BitWriter&& other) noexcept {
    if (this != &other) {
        Flush();
        out_file_ = std::move(other.out_file_);
        buffer_ = other.buffer_;
        bit_position_ = other.bit_position_;
        bytes_written_ = other.bytes_written_;
        other.buffer_ = 0;
        other.bit_position_ = 0;
        other.bytes_written_ = 0;
    }
    return *this;
}

void BitWriter::WriteBit(bool bit) {
    if (bit_position_ == 8) {
        Flush();
    }

    if (bit) {
        buffer_ |= (1 << (7 - bit_position_));
    }
    bit_position_++;
}

void BitWriter::WriteByte(unsigned char byte) {
    if (bit_position_ == 0) {
        out_file_.write(reinterpret_cast<const char*>(&byte), 1);
        bytes_written_++;
    } else {
        for (int i = 7; i >= 0; i--) {
            WriteBit((byte >> i) & 1);
        }
    }
}

void BitWriter::WriteBits(const std::vector<bool>& bits) {
    for (bool bit : bits) {
        WriteBit(bit);
    }
}

void BitWriter::Flush() {
    if (bit_position_ > 0) {
        out_file_.write(reinterpret_cast<const char*>(&buffer_), 1);
        bytes_written_++;
        buffer_ = 0;
        bit_position_ = 0;
    }
}

size_t BitWriter::tellp() const {
    return bytes_written_;
}
