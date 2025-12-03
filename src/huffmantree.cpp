#include "huffman/huffmantree.h"
#include "huffman/bitstream.h"
#include <stdexcept>
#include <functional>

namespace huffman {

HuffmanNode::HuffmanNode(uint8_t byte, uint64_t frequency)
    : byte(byte), frequency(frequency), left(nullptr), right(nullptr) {}

HuffmanNode::HuffmanNode(std::shared_ptr<HuffmanNode> left, std::shared_ptr<HuffmanNode> right)
    : byte(0), frequency(left->frequency + right->frequency), left(std::move(left)), right(std::move(right)) {}

bool HuffmanNodeComparator::operator()(const std::shared_ptr<HuffmanNode>& a, const std::shared_ptr<HuffmanNode>& b) const {
    // 最小堆：频率小的优先
    return a->frequency > b->frequency;
}

HuffmanTree::HuffmanTree(const std::vector<uint64_t>& frequency_table) {
    // 优先队列（最小堆）
    std::priority_queue<std::shared_ptr<HuffmanNode>, 
                       std::vector<std::shared_ptr<HuffmanNode>>, 
                       HuffmanNodeComparator> pq;

    // 创建叶子节点
    for (int i = 0; i < 256; ++i) {
        if (frequency_table[i] > 0) {
            pq.push(std::make_shared<HuffmanNode>(static_cast<uint8_t>(i), frequency_table[i]));
        }
    }

    // 如果只有一种字符，创建特殊的哈夫曼树
    if (pq.size() == 1) {
        auto single_node = pq.top();
        pq.pop();
        root_ = std::make_shared<HuffmanNode>(single_node, std::make_shared<HuffmanNode>(0, 0));
    } else {
        // 构建哈夫曼树
        while (pq.size() > 1) {
            auto left = pq.top();
            pq.pop();
            auto right = pq.top();
            pq.pop();

            auto internal_node = std::make_shared<HuffmanNode>(left, right);
            pq.push(internal_node);
        }

        root_ = pq.top();
        pq.pop();
    }

    // 生成编码表
    codes_.resize(256, {0, 0});
    generate_codes(root_, 0, 0);
}

HuffmanTree::HuffmanTree(const std::shared_ptr<HuffmanNode>& root)
    : root_(root) {
    codes_.resize(256, {0, 0});
    generate_codes(root_, 0, 0);
}

void HuffmanTree::generate_codes(const std::shared_ptr<HuffmanNode>& node, uint64_t current_code, int current_length) {
    if (!node) {
        return;
    }

    // 叶子节点
    if (!node->left && !node->right) {
        codes_[node->byte] = {current_code, current_length};
        return;
    }

    // 左子节点：0
    generate_codes(node->left, (current_code << 1) | 0, current_length + 1);
    // 右子节点：1
    generate_codes(node->right, (current_code << 1) | 1, current_length + 1);
}

const std::vector<std::pair<uint64_t, int>>& HuffmanTree::get_codes() const {
    return codes_;
}

std::shared_ptr<HuffmanNode> HuffmanTree::get_root() const {
    return root_;
}

void HuffmanTree::serialize(BitWriter& writer) const {
    // 递归序列化树结构
    // 0表示内部节点，1表示叶子节点，后面跟8位字节值
    std::function<void(const std::shared_ptr<HuffmanNode>&)> serialize_node = [&](const std::shared_ptr<HuffmanNode>& node) {
        if (!node) {
            return;
        }

        if (!node->left && !node->right) {
            writer.write_bit(true); // 叶子节点
            writer.write_byte(node->byte);
        } else {
            writer.write_bit(false); // 内部节点
            serialize_node(node->left);
            serialize_node(node->right);
        }
    };

    serialize_node(root_);
}

std::shared_ptr<HuffmanNode> HuffmanTree::deserialize(BitReader& reader) {
    bool is_leaf = reader.read_bit();
    
    if (is_leaf) {
        uint8_t byte = reader.read_byte();
        return std::make_shared<HuffmanNode>(byte, 0);
    } else {
        auto left = deserialize(reader);
        auto right = deserialize(reader);
        return std::make_shared<HuffmanNode>(left, right);
    }
}

} // namespace huffman