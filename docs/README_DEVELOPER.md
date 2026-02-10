# 命令行参数解析器 - 开发者文档

## 概述
ArgParser是一个轻量级、跨平台的C++命令行参数解析库，支持短选项、长选项、参数值和位置参数。

## 核心类: ArgParser

### 构造函数
```cpp
// 从main函数参数构造
ArgParser(int argc, char* argv[]);

// 从字符串向量构造
ArgParser(const std::vector<std::string>& args);
```

### 主要接口

#### 添加选项
```cpp
void addOption(const std::string& shortOpt, 
               const std::string& longOpt,
               const std::string& description,
               bool requiresValue = false);
```

参数说明：
- `shortOpt`: 短选项名（如 "h" 对应 -h）
- `longOpt`: 长选项名（如 "help" 对应 --help）
- `description`: 选项描述（显示在帮助信息中）
- `requiresValue`: 是否需要参数值

#### 解析参数
```cpp
void parse();
```

#### 检查选项存在性
```cpp
bool hasOption(const std::string& option) const;
```

#### 获取选项值
```cpp
std::string getOptionValue(const std::string& option) const;
```

#### 获取位置参数
```cpp
const std::vector<std::string>& getPositionalArgs() const;
```

#### 显示帮助信息
```cpp
void showHelp() const;
```

#### 获取程序名
```cpp
std::string getProgramName() const;
```

## 扩展接口

### 自定义错误处理
```cpp
// 继承ArgParser并重写错误处理
class CustomArgParser : public ArgParser {
public:
    using ArgParser::ArgParser;
    
protected:
    virtual void handleError(const std::string& message) {
        // 自定义错误处理逻辑
        std::cerr << "自定义错误: " << message << std::endl;
    }
};
```

### 批量添加选项
```cpp
void addOptions(const std::vector<std::tuple<std::string, std::string, std::string, bool>>& options) {
    for (const auto& [shortOpt, longOpt, desc, reqValue] : options) {
        addOption(shortOpt, longOpt, desc, reqValue);
    }
}
```

### 选项验证回调
```cpp
// 添加选项验证接口
void setOptionValidator(const std::string& option, 
                       std::function<bool(const std::string&)> validator);
```

### 自定义帮助格式
```cpp
void setHelpFormatter(std::function<void(const ArgParser&)> formatter) {
    helpFormatter_ = formatter;
}

void showHelp() const override {
    if (helpFormatter_) {
        helpFormatter_(*this);
    } else {
        ArgParser::showHelp();
    }
}
```

## 使用示例

### 基本用法
```cpp
#include "ArgParser.h"

int main(int argc, char* argv[]) {
    ArgParser parser(argc, argv);
    
    parser.addOption("h", "help", "显示帮助信息");
    parser.addOption("v", "version", "显示版本信息");
    parser.addOption("f", "file", "输入文件", true);
    parser.addOption("o", "output", "输出文件", true);
    
    parser.parse();
    
    if (parser.hasOption("help")) {
        parser.showHelp();
        return 0;
    }
    
    if (parser.hasOption("file")) {
        std::string filename = parser.getOptionValue("file");
        // 处理文件...
    }
}
```

### 高级用法 - 自定义验证
```cpp
class ValidatingArgParser : public ArgParser {
public:
    using ArgParser::ArgParser;
    
    void addOptionWithValidator(const std::string& shortOpt, 
                               const std::string& longOpt,
                               const std::string& description,
                               std::function<bool(const std::string&)> validator,
                               bool requiresValue = false) {
        size_t index = options_.size();
        addOption(shortOpt, longOpt, description, requiresValue);
        validators_[longOpt.empty() ? shortOpt : longOpt] = validator;
    }
    
    void parse() override {
        ArgParser::parse();
        validateOptions();
    }
    
private:
    std::unordered_map<std::string, std::function<bool(const std::string&)>> validators_;
    
    void validateOptions() {
        for (const auto& option : options_) {
            if (option.present && option.requiresValue) {
                auto it = validators_.find(option.longOpt.empty() ? option.shortOpt : option.longOpt);
                if (it != validators_.end() && !it->second(option.value)) {
                    throw std::runtime_error("选项值验证失败: " + option.value);
                }
            }
        }
    }
};
```

## 构建说明

### 使用CMake
```cmake
add_executable(your_program main.cpp ArgParser.cpp ArgParser.h)
target_include_directories(your_program PRIVATE .)
```

### 直接编译
```bash
g++ -std=c++11 -I. your_program.cpp ArgParser.cpp -o your_program
```

## 支持的语法格式

1. **短选项**: `-h`, `-v`
2. **长选项**: `--help`, `--version`
3. **带值短选项**: `-f file.txt`, `-f=file.txt`, `-ffile.txt`
4. **带值长选项**: `--file input.txt`, `--file=input.txt`
5. **组合短选项**: `-abc` (等价于 `-a -b -c`)
6. **位置参数**: `command arg1 arg2`
7. **选项终止符**: `--` (后面的参数都作为位置参数)

## 错误代码

- `0`: 成功
- `1`: 参数解析错误
- `2`: 选项验证失败

## 性能考虑

- 使用unordered_map快速查找选项
- 避免不必要的字符串拷贝
- 支持移动语义优化