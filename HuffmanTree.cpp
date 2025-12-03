#include "HuffmanTree.h"
#include <fstream>
#include <iostream>
#include <algorithm>

HuffmanTree::HuffmanTree() : root(nullptr), frequencyTable(256, 0) {
}

void HuffmanTree::calculateFrequencies(const std::string& inputFilePath) {
    std::ifstream file(inputFilePath, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("无法打开输入文件: " + inputFilePath);
    }

    const size_t bufferSize = 4096 * 1024; // 4MB缓冲区
    std::vector<uint8_t> buffer(bufferSize);

    while (file.read(reinterpret_cast<char*>(buffer.data()), bufferSize)) {
        size_t bytesRead = file.gcount();
        for (size_t i = 0; i < bytesRead; ++i) {
            frequencyTable[buffer[i]]++;
        }
    }
    
    // 处理最后一次读取的部分数据
    size_t lastBytesRead = file.gcount();
    if (lastBytesRead > 0) {
        for (size_t i = 0; i < lastBytesRead; ++i) {
            frequencyTable[buffer[i]]++;
        }
    }

    file.close();
}

void HuffmanTree::buildTree() {
    // 使用优先队列构建哈夫曼树（最小堆）
    std::priority_queue<std::shared_ptr<HuffmanNode>, 
                        std::vector<std::shared_ptr<HuffmanNode>>, 
                        std::greater<std::shared_ptr<HuffmanNode>>> pq;

    // 将所有有频率的字节加入优先队列
    for (int i = 0; i < 256; ++i) {
        if (frequencyTable[i] > 0) {
            pq.push(std::make_shared<HuffmanNode>(static_cast<uint8_t>(i), frequencyTable[i]));
        }
    }

    // 如果只有一种字符，特殊处理
    if (pq.size() == 1) {
        auto node = pq.top();
        pq.pop();
        pq.push(std::make_shared<HuffmanNode>(node->frequency, node, nullptr));
    }

    // 构建哈夫曼树
    while (pq.size() > 1) {
        // 取出频率最小的两个节点
        auto left = pq.top();
        pq.pop();
        auto right = pq.top();
        pq.pop();

        // 创建新的内部节点
        auto parent = std::make_shared<HuffmanNode>(left->frequency + right->frequency, left, right);
        pq.push(parent);
    }

    // 根节点
    if (!pq.empty()) {
        root = pq.top();
        generateCodeTable(root, "");
    }
}

void HuffmanTree::generateCodeTable(const std::shared_ptr<HuffmanNode>& node, const std::string& code) {
    if (!node) return;

    // 如果是叶节点，保存编码
    if (!node->left && !node->right) {
        codeTable[node->byte] = code;
        return;
    }

    // 递归处理左右子节点
    generateCodeTable(node->left, code + "0");
    generateCodeTable(node->right, code + "1");
}

const std::unordered_map<uint8_t, std::string>& HuffmanTree::getCodeTable() const {
    return codeTable;
}

const std::vector<uint64_t>& HuffmanTree::getFrequencyTable() const {
    return frequencyTable;
}

void HuffmanTree::rebuildTreeFromFrequencyTable(const std::vector<uint64_t>& freqTable) {
    frequencyTable = freqTable;
    buildTree();
}

std::shared_ptr<HuffmanNode> HuffmanTree::getRoot() const {
    return root;
}
