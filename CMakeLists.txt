cmake_minimum_required(VERSION 3.10)

project(HuffmanCompressor VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(huff 
    src/main.cpp
    src/HuffmanNode.cpp
    src/HuffmanTree.cpp
    src/BitWriter.cpp
    src/BitReader.cpp
    src/HuffmanCompressor.cpp
    src/HuffmanDecompressor.cpp
    src/ProgressBar.cpp
)

include_directories(src)

if(MSVC)
    target_compile_options(huff PRIVATE /W4 /WX)
else()
    target_compile_options(huff PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()
