cmake_minimum_required(VERSION 3.10)
project(huff-pack VERSION 1.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 优化选项
if(MSVC)
    add_compile_options(/O2 /W4)
else()
    add_compile_options(-O3 -Wall -Wextra -pedantic)
endif()

# 源文件
set(SOURCES
    main.cpp
    HuffmanTree.cpp
    BitWriter.cpp
    BitReader.cpp
    FileCompressor.cpp
    FileDecompressor.cpp
    CommandLineParser.cpp
)

# 头文件
set(HEADERS
    HuffmanNode.h
    HuffmanTree.h
    BitWriter.h
    BitReader.h
    FileCompressor.h
    FileDecompressor.h
    CommandLineParser.h
)

# 创建可执行文件
add_executable(huff-pack ${SOURCES} ${HEADERS})

# 设置输出目录
set_target_properties(huff-pack PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
