#pragma once

#include <memory>
#include <vector>
#include <string>
#include "HuffmanNode.h"
#include "BitWriter.h"
#include "BitReader.h"

class HuffmanTree {
public:
    explicit HuffmanTree(const std::vector<size_t>& frequencies);
    ~HuffmanTree() = default;

    HuffmanTree(const HuffmanTree&) = delete;
    HuffmanTree& operator=(const HuffmanTree&) = delete;

    HuffmanTree(HuffmanTree&&) noexcept;
    HuffmanTree& operator=(HuffmanTree&&) noexcept;

    std::vector<std::vector<bool>> BuildEncodingTable() const;
    void WriteTreeToFile(BitWriter& writer) const;
    static HuffmanTree ReadTreeFromFile(BitReader& reader);

    std::shared_ptr<HuffmanNode> GetRoot() const;

private:
    explicit HuffmanTree(std::shared_ptr<HuffmanNode> root);
    void BuildEncodingTableRecursive(std::shared_ptr<HuffmanNode> node, 
                                       std::vector<bool>& current_code, 
                                       std::vector<std::vector<bool>>& encoding_table) const;
    void WriteTreeRecursive(BitWriter& writer, std::shared_ptr<HuffmanNode> node) const;
    std::shared_ptr<HuffmanNode> ReadTreeRecursive(BitReader& reader) const;

    std::shared_ptr<HuffmanNode> root_;
};
