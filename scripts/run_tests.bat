@echo off
echo 正在测试命令行参数解析器...
echo.

echo 测试1: 帮助信息
ArgParserDemo.exe -h > test1_output.txt 2>&1
echo 测试1完成

echo 测试2: 版本信息  
ArgParserDemo.exe --version > test2_output.txt 2>&1
echo 测试2完成

echo 测试3: 文件选项
ArgParserDemo.exe -f input.txt -o output.txt file1 file2 > test3_output.txt 2>&1
echo 测试3完成

echo 测试4: 详细模式
ArgParserDemo.exe --verbose > test4_output.txt 2>&1
echo 测试4完成

echo 显示测试结果:
echo.
type test1_output.txt
echo.
type test2_output.txt  
echo.
type test3_output.txt
echo.
type test4_output.txt

del test*_output.txt
echo.
echo 所有测试完成!