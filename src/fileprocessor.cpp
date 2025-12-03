#include "huffman/fileprocessor.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <chrono>
#include <stdexcept>
#include <algorithm>

namespace huffman {

std::vector<uint64_t> FileProcessor::calculate_frequencies(const std::string& input_filename, uint64_t& file_size) {
    std::vector<uint64_t> frequency_table(256, 0);
    std::ifstream in_file(input_filename, std::ios::binary);
    
    if (!in_file.is_open()) {
        throw std::runtime_error("无法打开输入文件: " + input_filename);
    }

    uint8_t buffer[BUFFER_SIZE];
    file_size = 0;

    while (in_file.read(reinterpret_cast<char*>(buffer), BUFFER_SIZE)) {
        std::streamsize bytes_read = in_file.gcount();
        file_size += bytes_read;
        
        for (std::streamsize i = 0; i < bytes_read; ++i) {
            frequency_table[buffer[i]]++;
        }
    }

    // 处理剩余的字节
    std::streamsize bytes_read = in_file.gcount();
    if (bytes_read > 0) {
        file_size += bytes_read;
        for (std::streamsize i = 0; i < bytes_read; ++i) {
            frequency_table[buffer[i]]++;
        }
    }

    return frequency_table;
}

void FileProcessor::write_header(BitWriter& writer, const std::vector<uint64_t>& frequency_table, uint64_t original_size) {
    // 写入魔数
    writer.write_bits(MAGIC_NUMBER, 32);
    
    // 写入原始文件大小
    writer.write_bits(original_size, 64);
    
    // 写入频率表：统计有多少个非零频率的字节
    uint16_t non_zero_count = 0;
    for (uint64_t freq : frequency_table) {
        if (freq > 0) {
            non_zero_count++;
        }
    }
    writer.write_bits(non_zero_count, 16);
    
    // 写入每个非零频率的字节和频率
    for (int i = 0; i < 256; ++i) {
        if (frequency_table[i] > 0) {
            writer.write_byte(static_cast<uint8_t>(i));
            writer.write_bits(frequency_table[i], 64);
        }
    }
}

std::shared_ptr<HuffmanNode> FileProcessor::read_header(BitReader& reader, uint64_t& original_size) {
    // 读取魔数
    uint32_t magic_number = static_cast<uint32_t>(reader.read_bits(32));
    if (magic_number != MAGIC_NUMBER) {
        throw std::runtime_error("无效的压缩文件格式");
    }
    
    // 读取原始文件大小
    original_size = reader.read_bits(64);
    
    // 读取非零频率计数
    uint16_t non_zero_count = static_cast<uint16_t>(reader.read_bits(16));
    
    // 重建频率表
    std::vector<uint64_t> frequency_table(256, 0);
    for (uint16_t i = 0; i < non_zero_count; ++i) {
        uint8_t byte = reader.read_byte();
        uint64_t freq = reader.read_bits(64);
        frequency_table[byte] = freq;
    }
    
    // 重建哈夫曼树
    HuffmanTree tree(frequency_table);
    return tree.get_root();
}

void FileProcessor::show_progress(uint64_t processed, uint64_t total) {
    if (total == 0) {
        return;
    }

    const int bar_width = 50;
    double progress = static_cast<double>(processed) / total;
    int pos = static_cast<int>(bar_width * progress);

    std::cout << "[";
    for (int i = 0; i < bar_width; ++i) {
        if (i < pos) {
            std::cout << "=";
        } else if (i == pos) {
            std::cout << ">";
        } else {
            std::cout << " ";
        }
    }
    std::cout << "] " << std::fixed << std::setprecision(2) << progress * 100 << "%\r";
    std::cout.flush();
}

bool FileProcessor::compress(const std::string& input_filename, const std::string& output_filename) {
    try {
        auto start_time = std::chrono::high_resolution_clock::now();
        
        // 1. 统计频率
        std::cout << "正在统计文件频率..." << std::endl;
        uint64_t original_size = 0;
        std::vector<uint64_t> frequency_table = calculate_frequencies(input_filename, original_size);
        
        // 2. 构建哈夫曼树
        std::cout << "正在构建哈夫曼树..." << std::endl;
        HuffmanTree tree(frequency_table);
        const auto& codes = tree.get_codes();
        
        // 3. 压缩文件
        std::cout << "正在压缩文件..." << std::endl;
        BitWriter writer(output_filename);
        write_header(writer, frequency_table, original_size);
        
        std::ifstream in_file(input_filename, std::ios::binary);
        if (!in_file.is_open()) {
            throw std::runtime_error("无法打开输入文件: " + input_filename);
        }
        
        uint8_t buffer[BUFFER_SIZE];
        uint64_t processed = 0;
        
        while (in_file.read(reinterpret_cast<char*>(buffer), BUFFER_SIZE)) {
            std::streamsize bytes_read = in_file.gcount();
            processed += bytes_read;
            
            for (std::streamsize i = 0; i < bytes_read; ++i) {
                auto [code, length] = codes[buffer[i]];
                writer.write_bits(code, length);
            }
            
            show_progress(processed, original_size);
        }
        
        // 处理剩余字节
        std::streamsize bytes_read = in_file.gcount();
        if (bytes_read > 0) {
            processed += bytes_read;
            for (std::streamsize i = 0; i < bytes_read; ++i) {
                auto [code, length] = codes[buffer[i]];
                writer.write_bits(code, length);
            }
        }
        
        writer.flush();
        show_progress(original_size, original_size);
        std::cout << std::endl;
        
        // 4. 计算压缩后大小
        std::ifstream out_file(output_filename, std::ios::binary | std::ios::ate);
        uint64_t compressed_size = out_file.tellg();
        
        // 5. 显示统计信息
        auto end_time = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = end_time - start_time;
        
        double compression_ratio = static_cast<double>(compressed_size) / original_size * 100;
        
        std::cout << "压缩完成!" << std::endl;
        std::cout << "原始文件大小: " << original_size << " 字节" << std::endl;
        std::cout << "压缩后大小: " << compressed_size << " 字节" << std::endl;
        std::cout << "压缩率: " << std::fixed << std::setprecision(2) << compression_ratio << "%" << std::endl;
        std::cout << "总耗时: " << std::fixed << std::setprecision(2) << elapsed.count() << " 秒" << std::endl;
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "压缩失败: " << e.what() << std::endl;
        return false;
    }
}

bool FileProcessor::decompress(const std::string& input_filename, const std::string& output_filename) {
    try {
        auto start_time = std::chrono::high_resolution_clock::now();
        
        // 1. 读取文件头并重建哈夫曼树
        std::cout << "正在读取文件头..." << std::endl;
        BitReader reader(input_filename);
        uint64_t original_size = 0;
        auto root = read_header(reader, original_size);
        HuffmanTree tree(root);
        
        // 2. 解压文件
        std::cout << "正在解压文件..." << std::endl;
        std::ofstream out_file(output_filename, std::ios::binary);
        if (!out_file.is_open()) {
            throw std::runtime_error("无法打开输出文件: " + output_filename);
        }
        
        uint64_t processed = 0;
        auto current_node = root;
        
        while (processed < original_size && !reader.eof()) {
            try {
                bool bit = reader.read_bit();
                
                if (bit) {
                    current_node = current_node->right;
                } else {
                    current_node = current_node->left;
                }
                
                // 到达叶子节点
                if (!current_node->left && !current_node->right) {
                    out_file.put(static_cast<char>(current_node->byte));
                    processed++;
                    current_node = root;
                    
                    if (processed % BUFFER_SIZE == 0) {
                        show_progress(processed, original_size);
                    }
                }
            } catch (const std::runtime_error&) {
                // 忽略文件末尾的填充位
                break;
            }
        }
        
        show_progress(original_size, original_size);
        std::cout << std::endl;
        
        // 3. 显示统计信息
        auto end_time = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = end_time - start_time;
        
        std::ifstream in_file(input_filename, std::ios::binary | std::ios::ate);
        uint64_t compressed_size = in_file.tellg();
        
        std::cout << "解压完成!" << std::endl;
        std::cout << "压缩文件大小: " << compressed_size << " 字节" << std::endl;
        std::cout << "解压后大小: " << original_size << " 字节" << std::endl;
        std::cout << "总耗时: " << std::fixed << std::setprecision(2) << elapsed.count() << " 秒" << std::endl;
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "解压失败: " << e.what() << std::endl;
        return false;
    }
}

} // namespace huffman