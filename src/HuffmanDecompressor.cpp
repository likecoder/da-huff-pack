#include "HuffmanDecompressor.h"
#include <fstream>
#include <stdexcept>
#include <vector>

constexpr uint32_t kMagicNumber = 0x48554646; // 'HUFF'

HuffmanDecompressor::HuffmanDecompressor(const std::string& input_filename, 
                                             const std::string& output_filename)
    : input_filename_(input_filename), output_filename_(output_filename),
      compressed_size_(0), decompressed_size_(0) {
}

HuffmanDecompressor::HuffmanDecompressor(HuffmanDecompressor&& other) noexcept
    : input_filename_(std::move(other.input_filename_)),
      output_filename_(std::move(other.output_filename_)),
      compressed_size_(other.compressed_size_),
      decompressed_size_(other.decompressed_size_) {
    other.compressed_size_ = 0;
    other.decompressed_size_ = 0;
}

HuffmanDecompressor& HuffmanDecompressor::operator=(HuffmanDecompressor&& other) noexcept {
    if (this != &other) {
        input_filename_ = std::move(other.input_filename_);
        output_filename_ = std::move(other.output_filename_);
        compressed_size_ = other.compressed_size_;
        decompressed_size_ = other.decompressed_size_;
        other.compressed_size_ = 0;
        other.decompressed_size_ = 0;
    }
    return *this;
}

void HuffmanDecompressor::Decompress() {
    BitReader reader(input_filename_);
    ReadHeader(reader);

    HuffmanTree tree = HuffmanTree::ReadTreeFromFile(reader);
    DecompressData(reader, tree);
}

void HuffmanDecompressor::ReadHeader(BitReader& reader) {
    // Read magic number
    uint32_t magic = 0;
    for (int i = 3; i >= 0; i--) {
        unsigned char byte = reader.ReadByte();
        magic |= static_cast<uint32_t>(byte) << (i * 8);
    }

    if (magic != kMagicNumber) {
        throw std::runtime_error("Invalid compressed file format");
    }

    // Read decompressed size
    decompressed_size_ = 0;
    for (int i = 7; i >= 0; i--) {
        unsigned char byte = reader.ReadByte();
        decompressed_size_ |= static_cast<size_t>(byte) << (i * 8);
    }

    // Get compressed file size
    std::ifstream in_file(input_filename_, std::ios::binary | std::ios::ate);
    if (!in_file) {
        throw std::runtime_error("Failed to open input file: " + input_filename_);
    }
    compressed_size_ = in_file.tellg();
}

void HuffmanDecompressor::DecompressData(BitReader& reader, const HuffmanTree& tree) {
    std::ofstream out_file(output_filename_, std::ios::binary);
    if (!out_file) {
        throw std::runtime_error("Failed to open output file: " + output_filename_);
    }

    auto root = tree.GetRoot();
    auto current_node = root;
    size_t bytes_written = 0;

    while (bytes_written < decompressed_size_ && reader.HasMoreBits()) {
        bool bit = reader.ReadBit();

        if (bit) {
            current_node = current_node->GetRight();
        } else {
            current_node = current_node->GetLeft();
        }

        if (current_node->IsLeaf()) {
            unsigned char byte = current_node->GetByte();
            out_file.write(reinterpret_cast<const char*>(&byte), 1);
            bytes_written++;
            current_node = root;
        }
    }

    if (bytes_written != decompressed_size_) {
        throw std::runtime_error("Decompression failed: incomplete data");
    }
}

size_t HuffmanDecompressor::GetCompressedSize() const {
    return compressed_size_;
}

size_t HuffmanDecompressor::GetDecompressedSize() const {
    return decompressed_size_;
}
