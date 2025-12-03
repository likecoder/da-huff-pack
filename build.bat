@echo off
echo 正在编译哈夫曼编码工具...

:: 设置Visual Studio环境变量
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat"

:: 创建输出目录
if not exist bin mkdir bin

:: 编译源文件
cl /std:c++17 /O2 /W4 /Fe:bin\huff-pack.exe main.cpp HuffmanTree.cpp BitWriter.cpp BitReader.cpp FileCompressor.cpp FileDecompressor.cpp CommandLineParser.cpp

if %errorlevel% equ 0 (
    echo 编译成功！可执行文件位于 bin\huff-pack.exe
) else (
    echo 编译失败！
)

pause
