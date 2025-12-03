#pragma once

#include <memory>

class HuffmanNode {
public:
    explicit HuffmanNode(unsigned char byte = 0, size_t frequency = 0);
    HuffmanNode(std::shared_ptr<HuffmanNode> left, std::shared_ptr<HuffmanNode> right);
    ~HuffmanNode() = default;

    bool IsLeaf() const;

    unsigned char GetByte() const;
    size_t GetFrequency() const;
    std::shared_ptr<HuffmanNode> GetLeft() const;
    std::shared_ptr<HuffmanNode> GetRight() const;

private:
    unsigned char byte_;
    size_t frequency_;
    std::shared_ptr<HuffmanNode> left_;
    std::shared_ptr<HuffmanNode> right_;
};
