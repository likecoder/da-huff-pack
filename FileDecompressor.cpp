#include "FileDecompressor.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <chrono>
#include <algorithm>

std::vector<uint64_t> FileDecompressor::readHeader(BitReader& reader) {
    // 读取魔数（4字节）
    uint32_t magic = 0;
    for (int i = 0; i < 4; ++i) {
        magic = (magic << 8) | reader.readByte();
    }

    if (magic != MAGIC_NUMBER) {
        throw std::runtime_error("无效的压缩文件格式");
    }

    // 读取频率表（256个uint64_t，每个8字节）
    std::vector<uint64_t> frequencyTable(256, 0);
    for (int i = 0; i < 256; ++i) {
        uint64_t freq = 0;
        for (int j = 0; j < 8; ++j) {
            freq = (freq << 8) | reader.readByte();
        }
        frequencyTable[i] = freq;
    }

    return frequencyTable;
}

void FileDecompressor::showProgress(uint64_t bytesProcessed, uint64_t totalBytes) {
    if (totalBytes == 0) return;

    const int barWidth = 50;
    double progress = static_cast<double>(bytesProcessed) / totalBytes;
    int pos = static_cast<int>(barWidth * progress);

    std::cout << "\r解压进度: [";
    for (int i = 0; i < barWidth; ++i) {
        if (i < pos) std::cout << "=";
        else if (i == pos) std::cout << ">";
        else std::cout << " ";
    }
    std::cout << "] " << std::fixed << std::setprecision(2) << (progress * 100.0) << "%";
    std::cout.flush();
}

void FileDecompressor::decompress(const std::string& inputFilePath, const std::string& outputFilePath) {
    auto startTime = std::chrono::high_resolution_clock::now();

    try {
        // 1. 读取文件头
        BitReader reader(inputFilePath);
        std::cout << "正在读取文件头...\n";
        auto frequencyTable = readHeader(reader);

        // 2. 重建哈夫曼树
        HuffmanTree huffmanTree;
        std::cout << "正在重建哈夫曼树...\n";
        huffmanTree.rebuildTreeFromFrequencyTable(frequencyTable);
        auto root = huffmanTree.getRoot();

        // 3. 计算原始文件大小
        uint64_t totalBytes = 0;
        for (uint64_t freq : frequencyTable) {
            totalBytes += freq;
        }

        std::cout << "原始文件大小: " << totalBytes << " 字节\n";

        // 4. 解压文件
        std::cout << "正在解压文件...\n";
        std::ofstream output(outputFilePath, std::ios::binary);
        if (!output.is_open()) {
            throw std::runtime_error("无法打开输出文件: " + outputFilePath);
        }

        const size_t bufferSize = 4096 * 1024; // 4MB缓冲区
        std::vector<uint8_t> buffer(bufferSize);
        size_t bufferIndex = 0;
        uint64_t bytesProcessed = 0;
        auto currentNode = root;

        try {
            while (bytesProcessed < totalBytes) {
                // 遍历哈夫曼树找到叶节点
                while (currentNode->left || currentNode->right) {
                    bool bit = reader.readBit();
                    if (bit) {
                        currentNode = currentNode->right;
                    } else {
                        currentNode = currentNode->left;
                    }
                }

                // 找到叶节点，写入字节
                buffer[bufferIndex++] = currentNode->byte;
                bytesProcessed++;

                // 缓冲区满，写入文件
                if (bufferIndex == bufferSize) {
                    output.write(reinterpret_cast<const char*>(buffer.data()), bufferSize);
                    bufferIndex = 0;
                    showProgress(bytesProcessed, totalBytes);
                }

                // 重置到根节点
                currentNode = root;
            }
        } catch (const std::runtime_error& e) {
            // 忽略文件末尾的异常，因为可能有填充位
        }

        // 写入剩余的缓冲区内容
        if (bufferIndex > 0) {
            output.write(reinterpret_cast<const char*>(buffer.data()), bufferIndex);
        }

        output.close();
        reader.close();

        // 5. 计算解压后大小
        std::ifstream outputFile(outputFilePath, std::ios::binary | std::ios::ate);
        uint64_t decompressedSize = outputFile.tellg();
        outputFile.close();

        auto endTime = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);

        std::cout << "\n解压完成!\n";
        std::cout << "解压后文件大小: " << decompressedSize << " 字节\n";
        std::cout << "总耗时: " << duration.count() << " 毫秒\n";

    } catch (const std::exception& e) {
        std::cerr << "解压失败: " << e.what() << std::endl;
        throw;
    }
}
