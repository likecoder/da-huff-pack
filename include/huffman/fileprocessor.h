#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include "bitstream.h"
#include "huffmantree.h"

namespace huffman {

// 文件处理器类：处理压缩和解压逻辑
class FileProcessor {
private:
    static constexpr uint32_t MAGIC_NUMBER = 0x48554646; // "HUFF"魔数
    static constexpr size_t BUFFER_SIZE = 4096; // 4KB缓冲区

    // 统计文件中每个字节的频率
    static std::vector<uint64_t> calculate_frequencies(const std::string& input_filename, uint64_t& file_size);

    // 写入文件头（魔数、频率表或树结构、原始文件大小）
    static void write_header(BitWriter& writer, const std::vector<uint64_t>& frequency_table, uint64_t original_size);

    // 读取文件头
    static std::shared_ptr<HuffmanNode> read_header(BitReader& reader, uint64_t& original_size);

    // 显示进度条
    static void show_progress(uint64_t processed, uint64_t total);

public:
    // 压缩文件
    static bool compress(const std::string& input_filename, const std::string& output_filename);

    // 解压文件
    static bool decompress(const std::string& input_filename, const std::string& output_filename);
};

} // namespace huffman