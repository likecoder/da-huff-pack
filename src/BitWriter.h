#pragma once

#include <fstream>
#include <vector>

class BitWriter {
public:
    explicit BitWriter(const std::string& filename);
    ~BitWriter();

    BitWriter(const BitWriter&) = delete;
    BitWriter& operator=(const BitWriter&) = delete;

    BitWriter(BitWriter&&) noexcept;
    BitWriter& operator=(BitWriter&&) noexcept;

    void WriteBit(bool bit);
    void WriteByte(unsigned char byte);
    void WriteBits(const std::vector<bool>& bits);
    void Flush();

    size_t tellp() const;

private:
    std::ofstream out_file_;
    unsigned char buffer_;
    int bit_position_;
    size_t bytes_written_;
};
