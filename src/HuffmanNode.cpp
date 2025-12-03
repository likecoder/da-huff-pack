#include "HuffmanNode.h"

HuffmanNode::HuffmanNode(unsigned char byte, size_t frequency)
    : byte_(byte), frequency_(frequency), left_(nullptr), right_(nullptr) {
}

HuffmanNode::HuffmanNode(std::shared_ptr<HuffmanNode> left, std::shared_ptr<HuffmanNode> right)
    : byte_(0), frequency_(left->GetFrequency() + right->GetFrequency()),
      left_(std::move(left)), right_(std::move(right)) {
}

bool HuffmanNode::IsLeaf() const {
    return left_ == nullptr && right_ == nullptr;
}

unsigned char HuffmanNode::GetByte() const {
    return byte_;
}

size_t HuffmanNode::GetFrequency() const {
    return frequency_;
}

std::shared_ptr<HuffmanNode> HuffmanNode::GetLeft() const {
    return left_;
}

std::shared_ptr<HuffmanNode> HuffmanNode::GetRight() const {
    return right_;
}
