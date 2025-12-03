#include "HuffmanTree.h"
#include <queue>
#include <stdexcept>

struct CompareNodes {
    bool operator()(const std::shared_ptr<HuffmanNode>& a, 
                     const std::shared_ptr<HuffmanNode>& b) const {
        return a->GetFrequency() > b->GetFrequency();
    }
};

HuffmanTree::HuffmanTree(const std::vector<size_t>& frequencies) {
    if (frequencies.size() != 256) {
        throw std::invalid_argument("Frequencies vector must have exactly 256 elements");
    }

    std::priority_queue<std::shared_ptr<HuffmanNode>, 
                        std::vector<std::shared_ptr<HuffmanNode>>, 
                        CompareNodes> pq;

    for (int i = 0; i < 256; i++) {
        if (frequencies[i] > 0) {
            pq.push(std::make_shared<HuffmanNode>(static_cast<unsigned char>(i), frequencies[i]));
        }
    }

    if (pq.empty()) {
        throw std::runtime_error("Cannot build Huffman tree for empty file");
    }

    while (pq.size() > 1) {
        auto left = pq.top();
        pq.pop();

        auto right = pq.top();
        pq.pop();

        auto parent = std::make_shared<HuffmanNode>(left, right);
        pq.push(parent);
    }

    root_ = pq.top();
}

HuffmanTree::HuffmanTree(std::shared_ptr<HuffmanNode> root)
    : root_(std::move(root)) {
}

HuffmanTree::HuffmanTree(HuffmanTree&& other) noexcept
    : root_(std::move(other.root_)) {
    other.root_ = nullptr;
}

HuffmanTree& HuffmanTree::operator=(HuffmanTree&& other) noexcept {
    if (this != &other) {
        root_ = std::move(other.root_);
        other.root_ = nullptr;
    }
    return *this;
}

std::vector<std::vector<bool>> HuffmanTree::BuildEncodingTable() const {
    std::vector<std::vector<bool>> encoding_table(256);
    std::vector<bool> current_code;

    BuildEncodingTableRecursive(root_, current_code, encoding_table);

    return encoding_table;
}

void HuffmanTree::WriteTreeToFile(BitWriter& writer) const {
    WriteTreeRecursive(writer, root_);
}

HuffmanTree HuffmanTree::ReadTreeFromFile(BitReader& reader) {
    HuffmanTree tree(nullptr);
    auto root = tree.ReadTreeRecursive(reader);
    return HuffmanTree(root);
}

std::shared_ptr<HuffmanNode> HuffmanTree::GetRoot() const {
    return root_;
}

void HuffmanTree::BuildEncodingTableRecursive(std::shared_ptr<HuffmanNode> node, 
                                                   std::vector<bool>& current_code, 
                                                   std::vector<std::vector<bool>>& encoding_table) const {
    if (node->IsLeaf()) {
        encoding_table[node->GetByte()] = current_code;
        return;
    }

    current_code.push_back(false);
    BuildEncodingTableRecursive(node->GetLeft(), current_code, encoding_table);
    current_code.pop_back();

    current_code.push_back(true);
    BuildEncodingTableRecursive(node->GetRight(), current_code, encoding_table);
    current_code.pop_back();
}

void HuffmanTree::WriteTreeRecursive(BitWriter& writer, std::shared_ptr<HuffmanNode> node) const {
    if (node->IsLeaf()) {
        writer.WriteBit(true);
        writer.WriteByte(node->GetByte());
    } else {
        writer.WriteBit(false);
        WriteTreeRecursive(writer, node->GetLeft());
        WriteTreeRecursive(writer, node->GetRight());
    }
}

std::shared_ptr<HuffmanNode> HuffmanTree::ReadTreeRecursive(BitReader& reader) const {
    bool is_leaf = reader.ReadBit();

    if (is_leaf) {
        unsigned char byte = reader.ReadByte();
        return std::make_shared<HuffmanNode>(byte, 0);
    } else {
        auto left = ReadTreeRecursive(reader);
        auto right = ReadTreeRecursive(reader);
        return std::make_shared<HuffmanNode>(left, right);
    }
}
