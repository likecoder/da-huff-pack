#pragma once

#include <vector>
#include <queue>
#include <memory>
#include <cstdint>
#include "bitstream.h"

namespace huffman {

// 哈夫曼树节点结构
struct HuffmanNode {
    uint8_t byte;              // 字节值（仅叶子节点有效）
    uint64_t frequency;        // 频率
    std::shared_ptr<HuffmanNode> left;  // 左子节点
    std::shared_ptr<HuffmanNode> right; // 右子节点

    // 构造函数
    HuffmanNode(uint8_t byte, uint64_t frequency);
    HuffmanNode(std::shared_ptr<HuffmanNode> left, std::shared_ptr<HuffmanNode> right);
};

// 比较器：用于优先队列（最小堆）
struct HuffmanNodeComparator {
    bool operator()(const std::shared_ptr<HuffmanNode>& a, const std::shared_ptr<HuffmanNode>& b) const;
};

// 哈夫曼树类
class HuffmanTree {
private:
    std::shared_ptr<HuffmanNode> root_;
    std::vector<std::pair<uint64_t, int>> codes_; // 编码表：byte -> (code, length)

    // 递归生成编码表
    void generate_codes(const std::shared_ptr<HuffmanNode>& node, uint64_t current_code, int current_length);

public:
    // 从频率表构建哈夫曼树
    explicit HuffmanTree(const std::vector<uint64_t>& frequency_table);
    
    // 从树结构构建（用于解码）
    explicit HuffmanTree(const std::shared_ptr<HuffmanNode>& root);

    // 获取编码表
    const std::vector<std::pair<uint64_t, int>>& get_codes() const;

    // 获取根节点
    std::shared_ptr<HuffmanNode> get_root() const;

    // 序列化树结构（用于写入文件头）
    void serialize(BitWriter& writer) const;

    // 反序列化树结构（用于从文件头读取）
    static std::shared_ptr<HuffmanNode> deserialize(BitReader& reader);
};

} // namespace huffman