#pragma once
#include <memory>
#include <cstdint>

struct HuffmanNode {
    uint8_t byte;          // 字节值（仅叶节点有效）
    uint64_t frequency;    // 出现频率
    std::shared_ptr<HuffmanNode> left;  // 左子节点
    std::shared_ptr<HuffmanNode> right; // 右子节点

    // 构造函数
    HuffmanNode(uint8_t b, uint64_t freq) 
        : byte(b), frequency(freq), left(nullptr), right(nullptr) {}
    
    HuffmanNode(uint64_t freq, std::shared_ptr<HuffmanNode> l, std::shared_ptr<HuffmanNode> r)
        : byte(0), frequency(freq), left(l), right(r) {}

    // 比较运算符（用于优先队列）
    bool operator>(const HuffmanNode& other) const {
        return frequency > other.frequency;
    }
};