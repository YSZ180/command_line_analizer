#pragma once

#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <stdexcept>
#include <sstream>
#include <iostream>

class ArgParser {
public:
    ArgParser(int argc, char* argv[]);
    ArgParser(const std::vector<std::string>& args);

    // 添加选项定义
    void addOption(const std::string& shortOpt, const std::string& longOpt, 
                   const std::string& description, bool requiresValue = false);

    // 解析参数
    void parse();

    // 检查选项是否存在
    bool hasOption(const std::string& option) const;

    // 获取选项值
    std::string getOptionValue(const std::string& option) const;

    // 获取非选项参数（位置参数）
    const std::vector<std::string>& getPositionalArgs() const;

    // 显示帮助信息
    void showHelp() const;

    // 获取程序名称
    std::string getProgramName() const;

private:
    struct Option {
        std::string shortOpt;
        std::string longOpt;
        std::string description;
        bool requiresValue;
        bool present;
        std::string value;
    };

    std::vector<std::string> args_;
    std::string programName_;
    std::vector<std::string> positionalArgs_;
    std::vector<Option> options_;
    std::unordered_map<std::string, size_t> optionMap_; // shortOpt/longOpt -> index

    void validateOption(const std::string& option) const;
    size_t findOptionIndex(const std::string& option) const;
    void processShortOptions(const std::string& arg, size_t& i);
    void processLongOption(const std::string& arg, size_t& i);
};