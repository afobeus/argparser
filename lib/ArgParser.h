#pragma once

#include "BinarySearchTree.h"

namespace ArgumentParser {


class ArgParser {
public:
    explicit ArgParser(const std::string& parser_description);
    Argument AddStringArgument(const std::string& full_name, const std::string& description="");
    Argument AddStringArgument(char short_name, const std::string& full_name,
                               const std::string& description="");
    Argument AddIntArgument(const std::string& full_name, const std::string& description="");
    Argument AddIntArgument(char short_name, const std::string& full_name,
                            const std::string& description="");
    Argument AddFlag(const std::string& full_name, const std::string& description="");
    Argument AddFlag(char short_name, const std::string& full_name, const std::string& description="");

    bool Parse(const std::vector<std::string>& arg);
    bool Parse(int argc, char** argv);
    std::string GetStringValue(const std::string& full_name, int index=0);
    int GetIntValue(const std::string& full_name, int index=0);
    bool GetFlag(const std::string& full_name);
private:
    BinarySearchTree bst;
    std::string description;
    Node* nodes_by_short_name['z' - 'a' + 1] = {nullptr};
    Argument* last_argument = nullptr;
    std::vector<Argument*> positional_storage_{};

    template<typename ValueType>
    ValueType GetValue(const std::string& full_name, int index=0);
    template<typename ValueType>
    Argument AddArgument(const std::string& full_name, const std::string& param_description, char short_name='\0');

    static bool ProcessValue(Argument* argument, const std::string& value);
};

} // namespace ArgumentParser