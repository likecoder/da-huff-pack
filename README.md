# 哈夫曼编码与解码工具

一个高效的命令行文件压缩工具，使用C++17标准实现哈夫曼编码算法。

## 功能特性

- ✅ 支持任意二进制文件的压缩与解压（图片、视频、文档等）
- ✅ 使用现代C++17标准，代码清晰模块化
- ✅ 智能指针管理内存，避免内存泄漏
- ✅ 分块处理大文件，内存占用低
- ✅ 实时显示进度条和详细统计信息
- ✅ 跨平台支持（Windows、Linux、macOS）
- ✅ 最优前缀码生成，压缩效率高

## 技术实现

### 核心模块

1. **BitStream** - 位操作类
   - `BitWriter`: 处理位级别的写入操作
   - `BitReader`: 处理位级别的读取操作
   - 支持单个位、多个位和字节的读写
   - 自动缓冲区管理

2. **HuffmanTree** - 哈夫曼树类
   - 使用优先队列（最小堆）构建哈夫曼树
   - 递归生成最优前缀编码表
   - 支持树的序列化和反序列化
   - 智能指针管理节点生命周期

3. **FileProcessor** - 文件处理类
   - 统计文件字节频率
   - 写入/读取文件头（魔数、频率表、文件大小）
   - 压缩和解压主逻辑
   - 实时进度显示

## 编译方法

### 使用CMake（推荐）

```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

### 使用g++

```bash
g++ -std=c++17 src/*.cpp -o huffman -Iinclude
```

### 使用MSVC

```bash
cl /EHsc /std:c++17 src\*.cpp /Iinclude /Fe:huffman.exe
```

## 使用方法

### 压缩文件

```bash
huffman -c 输入文件 输出文件
```

### 解压文件

```bash
huffman -d 压缩文件 输出文件
```

### 显示帮助

```bash
huffman -h
```

### 显示版本

```bash
huffman -v
```

## 示例

```bash
# 压缩文本文件
huffman -c document.txt document.huf

# 压缩图片文件
huffman -c photo.jpg photo.huf

# 解压文件
huffman -d document.huf document_restore.txt
```

## 文件格式

压缩文件格式如下：

| 部分 | 大小 | 描述 |
|------|------|------|
| 魔数 | 4字节 | "HUFF" (0x48554646) |
| 原始大小 | 8字节 | 原始文件的字节数 |
| 非零频率计数 | 2字节 | 出现频率大于0的字节数量 |
| 频率表 | 可变 | 每个条目包含1字节值和8字节频率 |
| 压缩数据 | 可变 | 哈夫曼编码的位流数据 |

## 性能特点

- **时间复杂度**: O(n log n)，其中n是文件大小
- **空间复杂度**: O(n)，主要用于存储频率表和编码表
- **分块处理**: 使用4KB缓冲区，适合处理GB级大文件
- **高效位操作**: 直接操作位流，减少IO次数

## 代码结构

```
project/
├─ include/
│  └─ huffman/
│     ├─ bitstream.h      # 位操作类头文件
│     ├─ huffmantree.h    # 哈夫曼树类头文件
│     └─ fileprocessor.h  # 文件处理类头文件
├─ src/
│  ├─ main.cpp           # 主函数和命令行解析
│  ├─ bitstream.cpp      # 位操作类实现
│  ├─ huffmantree.cpp    # 哈夫曼树类实现
│  └─ fileprocessor.cpp  # 文件处理类实现
├─ CMakeLists.txt        # CMake构建文件
└─ README.md            # 项目文档
```

## 注意事项

1. 压缩后的文件只能用本工具解压
2. 确保有足够的磁盘空间存储输出文件
3. 处理大文件时可能需要较长时间，请耐心等待
4. 建议为压缩文件使用`.huf`扩展名以便识别

## 许可证

MIT License

## 作者

由AI助手开发