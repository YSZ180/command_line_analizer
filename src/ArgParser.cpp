#include "ArgParser.h"
#include <algorithm>
#include <cctype>
#include <cstdio>

ArgParser::ArgParser(int argc, char* argv[]) {
    if (argc > 0) {
        programName_ = argv[0];
        for (int i = 1; i < argc; ++i) {
            args_.push_back(argv[i]);
        }
    }
}

ArgParser::ArgParser(const std::vector<std::string>& args) 
    : args_(args) {
    if (!args.empty()) {
        programName_ = args[0];
    }
}

void ArgParser::addOption(const std::string& shortOpt, const std::string& longOpt, 
                         const std::string& description, bool requiresValue) {
    if (shortOpt.empty() && longOpt.empty()) {
        throw std::invalid_argument("Both short and long options cannot be empty");
    }

    Option option;
    option.shortOpt = shortOpt;
    option.longOpt = longOpt;
    option.description = description;
    option.requiresValue = requiresValue;
    option.present = false;
    option.value = "";

    size_t index = options_.size();
    options_.push_back(option);

    if (!shortOpt.empty()) {
        optionMap_["-" + shortOpt] = index;
        optionMap_[shortOpt] = index; // Also map without dash for convenience
    }
    if (!longOpt.empty()) {
        optionMap_["--" + longOpt] = index;
        optionMap_[longOpt] = index; // Also map without dashes for convenience
    }
}

void ArgParser::parse() {
    positionalArgs_.clear();
    for (auto& option : options_) {
        option.present = false;
        option.value = "";
    }

    size_t i = 0;
    while (i < args_.size()) {
        const std::string& arg = args_[i];

        if (arg == "--") {
            // End of options, remaining are positional
            ++i;
            while (i < args_.size()) {
                positionalArgs_.push_back(args_[i]);
                ++i;
            }
            break;
        }
        else if (arg.size() > 1 && arg[0] == '-') {
            if (arg.size() > 2 && arg[1] == '-') {
                // Long option (--option)
                processLongOption(arg, i);
            }
            else {
                // Short option (-a) or combined short options (-abc)
                processShortOptions(arg, i);
            }
        }
        else {
            // Positional argument
            positionalArgs_.push_back(arg);
            ++i;
        }
    }
}

void ArgParser::processShortOptions(const std::string& arg, size_t& i) {
    const std::string optStr = arg.substr(1); // Remove leading '-'
    
    for (size_t j = 0; j < optStr.size(); ++j) {
        std::string shortOpt(1, optStr[j]);
        size_t index = findOptionIndex(shortOpt);
        
        if (index == static_cast<size_t>(-1)) {
            std::stringstream ss;
            ss << "Unknown option: -" << shortOpt;
            throw std::runtime_error(ss.str());
        }

        Option& option = options_[index];
        option.present = true;

        if (option.requiresValue) {
            if (j + 1 < optStr.size()) {
                // Value is attached to the option (e.g., -fvalue)
                option.value = optStr.substr(j + 1);
                break;
            }
            else if (i + 1 < args_.size()) {
                // Value is next argument
                option.value = args_[++i];
            }
            else {
                std::stringstream ss;
                ss << "Option -" << shortOpt << " requires a value";
                throw std::runtime_error(ss.str());
            }
            break; // Done with this argument
        }
    }
    ++i;
}

void ArgParser::processLongOption(const std::string& arg, size_t& i) {
    std::string optStr = arg.substr(2); // Remove leading '--'
    std::string value;
    
    // Check if option contains '='
    size_t equalPos = optStr.find('=');
    if (equalPos != std::string::npos) {
        value = optStr.substr(equalPos + 1);
        optStr = optStr.substr(0, equalPos);
    }

    size_t index = findOptionIndex(optStr);
    if (index == static_cast<size_t>(-1)) {
        std::stringstream ss;
        ss << "Unknown option: --" << optStr;
        throw std::runtime_error(ss.str());
    }

    Option& option = options_[index];
    option.present = true;

    if (option.requiresValue) {
        if (!value.empty()) {
            option.value = value;
        }
        else if (i + 1 < args_.size()) {
            option.value = args_[++i];
        }
        else {
            std::stringstream ss;
            ss << "Option --" << optStr << " requires a value";
            throw std::runtime_error(ss.str());
        }
    }
    else if (!value.empty()) {
        std::stringstream ss;
        ss << "Option --" << optStr << " does not take a value";
        throw std::runtime_error(ss.str());
    }
    ++i;
}

bool ArgParser::hasOption(const std::string& option) const {
    size_t index = findOptionIndex(option);
    if (index == static_cast<size_t>(-1)) {
        return false;
    }
    return options_[index].present;
}

std::string ArgParser::getOptionValue(const std::string& option) const {
    size_t index = findOptionIndex(option);
    if (index == static_cast<size_t>(-1)) {
        throw std::runtime_error("Unknown option: " + option);
    }
    if (!options_[index].present) {
        throw std::runtime_error("Option not present: " + option);
    }
    if (!options_[index].requiresValue) {
        throw std::runtime_error("Option does not take a value: " + option);
    }
    return options_[index].value;
}

const std::vector<std::string>& ArgParser::getPositionalArgs() const {
    return positionalArgs_;
}

void ArgParser::showHelp() const {
    printf("Usage: %s [OPTIONS] [ARGS...]\n\n", programName_.c_str());
    printf("Options:\n");
    
    for (const auto& option : options_) {
        printf("  ");
        if (!option.shortOpt.empty()) {
            printf("-%s", option.shortOpt.c_str());
            if (!option.longOpt.empty()) {
                printf(", ");
            }
        }
        if (!option.longOpt.empty()) {
            printf("--%s", option.longOpt.c_str());
        }
        if (option.requiresValue) {
            printf(" VALUE");
        }
        printf("\n      %s\n\n", option.description.c_str());
    }
}

std::string ArgParser::getProgramName() const {
    return programName_;
}

size_t ArgParser::findOptionIndex(const std::string& option) const {
    auto it = optionMap_.find(option);
    if (it != optionMap_.end()) {
        return it->second;
    }
    
    // Try with dashes if not found
    if (option.size() > 0 && option[0] != '-') {
        if (option.size() == 1) {
            auto it2 = optionMap_.find("-" + option);
            if (it2 != optionMap_.end()) return it2->second;
        }
        auto it3 = optionMap_.find("--" + option);
        if (it3 != optionMap_.end()) return it3->second;
    }
    
    return static_cast<size_t>(-1);
}

void ArgParser::validateOption(const std::string& option) const {
    if (findOptionIndex(option) == static_cast<size_t>(-1)) {
        throw std::runtime_error("Unknown option: " + option);
    }
}