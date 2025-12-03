#pragma once

#include <string>
#include <vector>
#include "HuffmanTree.h"
#include "BitWriter.h"

class HuffmanCompressor {
public:
    explicit HuffmanCompressor(const std::string& input_filename, 
                                 const std::string& output_filename);
    ~HuffmanCompressor() = default;

    HuffmanCompressor(const HuffmanCompressor&) = delete;
    HuffmanCompressor& operator=(const HuffmanCompressor&) = delete;

    HuffmanCompressor(HuffmanCompressor&&) noexcept;
    HuffmanCompressor& operator=(HuffmanCompressor&&) noexcept;

    void Compress();

    size_t GetOriginalSize() const;
    size_t GetCompressedSize() const;

private:
    void CalculateFrequencies();
    void WriteHeader(BitWriter& writer);
    void CompressData(BitWriter& writer, const std::vector<std::vector<bool>>& encoding_table);

    std::string input_filename_;
    std::string output_filename_;
    std::vector<size_t> frequencies_;
    size_t original_size_;
    size_t compressed_size_;
};
