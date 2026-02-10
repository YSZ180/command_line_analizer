# 命令行参数解析器 - 用户指南

## 简介
命令行参数解析器是一个功能强大的工具，用于解析和处理命令行参数，支持多种选项格式和参数类型。

## 快速开始

### 基本用法
```bash
# 显示帮助信息
./ArgParserDemo -h
./ArgParserDemo --help

# 显示版本信息
./ArgParserDemo -v
./ArgParserDemo --version

# 使用文件选项
./ArgParserDemo -f input.txt -o output.txt

# 使用详细模式
./ArgParserDemo --verbose
```

## 支持的选项格式

### 1. 短选项
```bash
# 单个短选项
./program -h

# 带值的短选项
./program -f file.txt
./program -f=file.txt
./program -ffile.txt

# 组合短选项
./program -abc    # 等价于 -a -b -c
```

### 2. 长选项
```bash
# 单个长选项
./program --help

# 带值的长选项
./program --file input.txt
./program --file=input.txt
```

### 3. 混合使用
```bash
./program -f input.txt --output=output.txt -v file1 file2
```

### 4. 位置参数
```bash
# file1 和 file2 是位置参数
./program -f input.txt file1 file2

# 使用 -- 分隔选项和位置参数
./program --file input.txt -- file1 file2
```

## 完整的选项说明

### 可用选项
| 短选项 | 长选项    | 参数值 | 说明             |
|--------|-----------|--------|------------------|
| `-h`   | `--help`    | 否     | 显示帮助信息     |
| `-v`   | `--version` | 否     | 显示版本信息     |
| `-f`   | `--file`    | 是     | 指定输入文件     |
| `-o`   | `--output`  | 是     | 指定输出文件     |
| `-V`   | `--verbose` | 否     | 启用详细输出模式 |

## 使用示例

### 示例 1: 基本帮助
```bash
./ArgParserDemo -h
```
输出:
```
Usage: ArgParserDemo [OPTIONS] [ARGS...]

Options:
  -h, --help
      显示帮助信息

  -v, --version
      显示版本信息

  -f, --file VALUE
      指定输入文件

  -o, --output VALUE
      指定输出文件

  -V, --verbose
      详细输出模式
```

### 示例 2: 文件处理
```bash
./ArgParserDemo -f input.txt -o result.txt --verbose
```
输出:
```
输入文件: input.txt
输出文件: result.txt
详细模式已启用
```

### 示例 3: 处理多个文件
```bash
./ArgParserDemo --file data.txt file1.txt file2.txt file3.txt
```
输出:
```
输入文件: data.txt
位置参数: file1.txt file2.txt file3.txt
```

### 示例 4: 版本信息
```bash
./ArgParserDemo --version
```
输出:
```
命令行参数解析器 v1.0.0
```

## 错误处理

### 未知选项
```bash
./ArgParserDemo -x
```
输出:
```
错误: Unknown option: -x
```

### 缺少参数值
```bash
./ArgParserDemo -f
```
输出:
```
错误: Option -f requires a value
```

### 选项不兼容
```bash
./ArgParserDemo --help --version
# 帮助信息优先显示
```

## 高级用法

### 使用等号赋值
```bash
./ArgParserDemo --file=input.txt --output=result.txt
```

### 组合短选项
```bash
./ArgParserDemo -vVf input.txt
# 等价于: -v -V -f input.txt
```

### 终止选项解析
```bash
./ArgParserDemo -f input.txt -- -o output.txt
# -o 和 output.txt 被视为位置参数
```

## 环境要求

### 系统要求
- Windows 7及以上
- Linux (各主要发行版)
- macOS 10.12及以上

### 运行时要求
- C++运行时库（通常系统自带）
- 无需额外依赖

## 常见问题

### Q: 选项区分大小写吗？
A: 是的，选项区分大小写。`-v` 和 `-V` 是不同的选项。

### Q: 支持哪些参数值格式？
A: 支持空格分隔、等号连接和紧接格式：
- `-f file.txt` (空格分隔)
- `-f=file.txt` (等号连接)  
- `-ffile.txt` (紧接格式)

### Q: 如何处理包含空格的参数值？
A: 使用引号包裹：
```bash
./ArgParserDemo -f "file with spaces.txt"
```

### Q: 支持否定选项吗？
A: 当前版本不支持，但可以通过添加相反选项实现：
```bash
# 可以添加 --no-verbose 选项
./ArgParserDemo --no-verbose
```

## 获取帮助

如果遇到问题，可以使用以下方式获取帮助：
1. 查看内置帮助：`./ArgParserDemo -h`
2. 检查语法格式是否正确
3. 确保选项和参数值的正确匹配

## 版本信息
- 当前版本: v1.0.0
- 最后更新: 2026-02-10
- 许可证: MIT License