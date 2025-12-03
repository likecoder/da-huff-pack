@echo off
echo 正在编译哈夫曼编码工具...
echo 请确保已安装支持C++17的编译器（g++或MSVC）
echo.

:: 尝试使用g++编译
g++ --version >nul 2>&1
if %errorlevel% equ 0 (
    echo 使用g++编译...
    g++ -std=c++17 src\*.cpp -o huffman.exe -Iinclude -Wall -Wextra -O2
    if %errorlevel% equ 0 (
        echo.
        echo 编译成功！可执行文件: huffman.exe
        echo 使用方法: huffman.exe -h
        exit /b 0
    ) else (
        echo g++编译失败
    )
)

:: 尝试使用MSVC编译
cl /? >nul 2>&1
if %errorlevel% equ 0 (
    echo 使用MSVC编译...
    cl /EHsc /std:c++17 src\*.cpp /Iinclude /Fe:huffman.exe /W4 /O2
    if %errorlevel% equ 0 (
        echo.
        echo 编译成功！可执行文件: huffman.exe
        echo 使用方法: huffman.exe -h
        exit /b 0
    ) else (
        echo MSVC编译失败
    )
)

echo.
echo 错误: 未找到C++编译器
请安装支持C++17的编译器（如MinGW-w64或Visual Studio）
并确保编译器已添加到系统环境变量PATH中
pause