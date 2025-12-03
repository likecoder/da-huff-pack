#include "HuffmanCompressor.h"
#include <fstream>
#include <stdexcept>
#include <vector>

constexpr uint32_t kMagicNumber = 0x48554646; // 'HUFF'

HuffmanCompressor::HuffmanCompressor(const std::string& input_filename, 
                                         const std::string& output_filename)
    : input_filename_(input_filename), output_filename_(output_filename),
      frequencies_(256, 0), original_size_(0), compressed_size_(0) {
}

HuffmanCompressor::HuffmanCompressor(HuffmanCompressor&& other) noexcept
    : input_filename_(std::move(other.input_filename_)),
      output_filename_(std::move(other.output_filename_)),
      frequencies_(std::move(other.frequencies_)),
      original_size_(other.original_size_),
      compressed_size_(other.compressed_size_) {
    other.original_size_ = 0;
    other.compressed_size_ = 0;
}

HuffmanCompressor& HuffmanCompressor::operator=(HuffmanCompressor&& other) noexcept {
    if (this != &other) {
        input_filename_ = std::move(other.input_filename_);
        output_filename_ = std::move(other.output_filename_);
        frequencies_ = std::move(other.frequencies_);
        original_size_ = other.original_size_;
        compressed_size_ = other.compressed_size_;
        other.original_size_ = 0;
        other.compressed_size_ = 0;
    }
    return *this;
}

void HuffmanCompressor::Compress() {
    CalculateFrequencies();

    HuffmanTree tree(frequencies_);
    auto encoding_table = tree.BuildEncodingTable();

    BitWriter writer(output_filename_);
    WriteHeader(writer);

    tree.WriteTreeToFile(writer);
    CompressData(writer, encoding_table);

    writer.Flush();
    compressed_size_ = writer.tellp(); // This won't work directly, need to implement
}

void HuffmanCompressor::CalculateFrequencies() {
    std::ifstream in_file(input_filename_, std::ios::binary);
    if (!in_file) {
        throw std::runtime_error("Failed to open input file: " + input_filename_);
    }

    unsigned char byte;
    while (in_file.read(reinterpret_cast<char*>(&byte), 1)) {
        frequencies_[byte]++;
        original_size_++;
    }
}

void HuffmanCompressor::WriteHeader(BitWriter& writer) {
    // Write magic number
    uint32_t magic = kMagicNumber;
    for (int i = 3; i >= 0; i--) {
        writer.WriteByte(static_cast<unsigned char>((magic >> (i * 8)) & 0xFF));
    }

    // Write original size
    for (int i = 7; i >= 0; i--) {
        writer.WriteByte(static_cast<unsigned char>((original_size_ >> (i * 8)) & 0xFF));
    }
}

void HuffmanCompressor::CompressData(BitWriter& writer, const std::vector<std::vector<bool>>& encoding_table) {
    std::ifstream in_file(input_filename_, std::ios::binary);
    if (!in_file) {
        throw std::runtime_error("Failed to open input file: " + input_filename_);
    }

    unsigned char byte;
    while (in_file.read(reinterpret_cast<char*>(&byte), 1)) {
        writer.WriteBits(encoding_table[byte]);
    }
}

size_t HuffmanCompressor::GetOriginalSize() const {
    return original_size_;
}

size_t HuffmanCompressor::GetCompressedSize() const {
    return compressed_size_;
}
