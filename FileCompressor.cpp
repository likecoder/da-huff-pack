#include "FileCompressor.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <chrono>
#include <algorithm>

void FileCompressor::writeHeader(BitWriter& writer, const std::vector<uint64_t>& frequencyTable) {
    // 写入魔数（4字节）
    uint32_t magic = MAGIC_NUMBER;
    for (int i = 0; i < 4; ++i) {
        writer.writeByte(static_cast<uint8_t>((magic >> (24 - i * 8)) & 0xFF));
    }

    // 写入频率表（256个uint64_t，每个8字节）
    for (uint64_t freq : frequencyTable) {
        for (int i = 0; i < 8; ++i) {
            writer.writeByte(static_cast<uint8_t>((freq >> (56 - i * 8)) & 0xFF));
        }
    }
}

void FileCompressor::showProgress(uint64_t bytesProcessed, uint64_t totalBytes) {
    if (totalBytes == 0) return;

    const int barWidth = 50;
    double progress = static_cast<double>(bytesProcessed) / totalBytes;
    int pos = static_cast<int>(barWidth * progress);

    std::cout << "\r压缩进度: [";
    for (int i = 0; i < barWidth; ++i) {
        if (i < pos) std::cout << "=";
        else if (i == pos) std::cout << ">";
        else std::cout << " ";
    }
    std::cout << "] " << std::fixed << std::setprecision(2) << (progress * 100.0) << "%";
    std::cout.flush();
}

void FileCompressor::compress(const std::string& inputFilePath, const std::string& outputFilePath) {
    auto startTime = std::chrono::high_resolution_clock::now();

    try {
        // 1. 计算文件大小
        std::ifstream inputFile(inputFilePath, std::ios::binary | std::ios::ate);
        if (!inputFile.is_open()) {
            throw std::runtime_error("无法打开输入文件: " + inputFilePath);
        }
        uint64_t totalBytes = inputFile.tellg();
        inputFile.close();

        std::cout << "原始文件大小: " << totalBytes << " 字节\n";

        // 2. 统计频率
        HuffmanTree huffmanTree;
        std::cout << "正在统计字符频率...\n";
        huffmanTree.calculateFrequencies(inputFilePath);

        // 3. 构建哈夫曼树
        std::cout << "正在构建哈夫曼树...\n";
        huffmanTree.buildTree();
        auto& codeTable = huffmanTree.getCodeTable();

        // 4. 压缩文件
        std::cout << "正在压缩文件...\n";
        BitWriter writer(outputFilePath);
        writeHeader(writer, huffmanTree.getFrequencyTable());

        std::ifstream input(inputFilePath, std::ios::binary);
        if (!input.is_open()) {
            throw std::runtime_error("无法打开输入文件: " + inputFilePath);
        }

        const size_t bufferSize = 4096 * 1024; // 4MB缓冲区
        std::vector<uint8_t> buffer(bufferSize);
        uint64_t bytesProcessed = 0;

        while (input.read(reinterpret_cast<char*>(buffer.data()), bufferSize)) {
            size_t bytesRead = input.gcount();
            for (size_t i = 0; i < bytesRead; ++i) {
                writer.writeBits(codeTable.at(buffer[i]));
            }
            bytesProcessed += bytesRead;
            showProgress(bytesProcessed, totalBytes);
        }
        
        // 处理最后一次读取的部分数据
        size_t lastBytesRead = input.gcount();
        if (lastBytesRead > 0) {
            for (size_t i = 0; i < lastBytesRead; ++i) {
                writer.writeBits(codeTable.at(buffer[i]));
            }
            bytesProcessed += lastBytesRead;
            showProgress(bytesProcessed, totalBytes);
        }

        writer.flush();
        input.close();

        // 5. 计算压缩后大小
        std::ifstream outputFile(outputFilePath, std::ios::binary | std::ios::ate);
        uint64_t compressedSize = outputFile.tellg();
        outputFile.close();

        auto endTime = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);

        std::cout << "\n压缩完成!\n";
        std::cout << "压缩后文件大小: " << compressedSize << " 字节\n";
        std::cout << "压缩率: " << std::fixed << std::setprecision(2) << 
            (1.0 - static_cast<double>(compressedSize) / totalBytes) * 100.0 << "%\n";
        std::cout << "总耗时: " << duration.count() << " 毫秒\n";

    } catch (const std::exception& e) {
        std::cerr << "压缩失败: " << e.what() << std::endl;
        throw;
    }
}
