#include "BitWriter.h"
#include <iostream>

int main() {
    try {
        BitWriter writer("test_output.bin");
        
        // 测试写入单个字节
        writer.writeByte(0x41); // 'A'
        writer.writeByte(0x42); // 'B'
        writer.writeByte(0x43); // 'C'
        
        // 测试写入位
        writer.writeBits("10101010");
        writer.writeBits("11001100");
        
        writer.flush();
        writer.close();
        
        std::cout << "测试文件写入成功!" << std::endl;
        
        // 检查文件大小
        std::ifstream file("test_output.bin", std::ios::binary | std::ios::ate);
        if (file.is_open()) {
            std::cout << "文件大小: " << file.tellg() << " 字节" << std::endl;
            file.close();
        } else {
            std::cout << "无法打开测试文件" << std::endl;
        }
        
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}