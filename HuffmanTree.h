#pragma once
#include <vector>
#include <unordered_map>
#include <queue>
#include <memory>
#include <string>
#include <cstdint>
#include "HuffmanNode.h"

class HuffmanTree {
private:
    std::shared_ptr<HuffmanNode> root; // 哈夫曼树的根节点
    std::unordered_map<uint8_t, std::string> codeTable; // 哈夫曼编码表
    std::vector<uint64_t> frequencyTable; // 频率表（256个字节的频率）

    // 递归生成哈夫曼编码表
    void generateCodeTable(const std::shared_ptr<HuffmanNode>& node, const std::string& code);

public:
    HuffmanTree();
    ~HuffmanTree() = default;

    // 统计文件中每个字节的频率
    void calculateFrequencies(const std::string& inputFilePath);

    // 从频率表构建哈夫曼树
    void buildTree();

    // 获取哈夫曼编码表
    const std::unordered_map<uint8_t, std::string>& getCodeTable() const;

    // 获取频率表
    const std::vector<uint64_t>& getFrequencyTable() const;

    // 从频率表重建哈夫曼树（用于解码）
    void rebuildTreeFromFrequencyTable(const std::vector<uint64_t>& freqTable);

    // 获取根节点
    std::shared_ptr<HuffmanNode> getRoot() const;
};
