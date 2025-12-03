#pragma once

#include <string>
#include "HuffmanTree.h"
#include "BitReader.h"

class HuffmanDecompressor {
public:
    explicit HuffmanDecompressor(const std::string& input_filename, 
                                   const std::string& output_filename);
    ~HuffmanDecompressor() = default;

    HuffmanDecompressor(const HuffmanDecompressor&) = delete;
    HuffmanDecompressor& operator=(const HuffmanDecompressor&) = delete;

    HuffmanDecompressor(HuffmanDecompressor&&) noexcept;
    HuffmanDecompressor& operator=(HuffmanDecompressor&&) noexcept;

    void Decompress();

    size_t GetCompressedSize() const;
    size_t GetDecompressedSize() const;

private:
    void ReadHeader(BitReader& reader);
    void DecompressData(BitReader& reader, const HuffmanTree& tree);

    std::string input_filename_;
    std::string output_filename_;
    size_t compressed_size_;
    size_t decompressed_size_;
};
