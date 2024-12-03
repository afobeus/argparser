#pragma once

#include "BinarySearchTree.h"

#include <string>
#include <vector>
#include <iostream>

namespace ArgumentParser {
class ArgParser;

class Argument {
public:
    explicit Argument() = default;
    explicit Argument(const std::string& full_name, const std::string& description, char short_name, ArgParser* parser);

    template<typename ValueStorage>
    Argument& StoreValue(ValueStorage& value_storage) {
        value_ = &value_storage;
        return *this;
    }

    template<typename ValueStorage>
    Argument& StoreValues(ValueStorage& value_storage) {
        return StoreValue(value_storage);
    }

    template<typename ValueType>
    Argument& Default(ValueType new_value) {
        if constexpr (std::is_same_v<ValueType, const char*>)
            value_ = new std::string(new_value);
        else
            value_ = new ValueType(new_value);
        is_default_ = true;
        CallDelDefault();
        return *this;
    }
    Argument& Positional();
    Argument& MultiValue(size_t min_value=1);

    NodeValue* value();
    bool multi_value() const;
    size_t min_multi_value() const;
    size_t arguments_count() const;
    void increase_arguments_count();
    char short_name();
    std::string full_name();
    std::string description();
    void CallDelDefault();
    bool is_default();
private:
    NodeValue value_;
    ArgParser* parser_;
    char short_name_;
    std::string full_name_;
    std::string description_;
    bool multi_value_;
    bool is_default_;
    size_t min_multi_value_;
    int arguments_count_;
};

class ArgParser {
    friend Argument& Argument::Positional();
    friend void Argument::CallDelDefault();

public:
    explicit ArgParser(const std::string& parser_description);
    Argument& AddStringArgument(const std::string& full_name, const std::string& description="");
    Argument& AddStringArgument(char short_name, const std::string& full_name,
                               const std::string& description="");
    Argument& AddIntArgument(const std::string& full_name, const std::string& description="");
    Argument& AddIntArgument(char short_name, const std::string& full_name,
                            const std::string& description="");
    Argument& AddFlag(const std::string& full_name, const std::string& description="");
    Argument& AddFlag(char short_name, const std::string& full_name, const std::string& description="");

    bool Parse(const std::vector<std::string>& arg);
    bool Parse(int argc, char** argv);
    std::string GetStringValue(const std::string& full_name, int index=0);
    int GetIntValue(const std::string& full_name, int index=0);
    bool GetFlag(const std::string& full_name);

    void AddHelp(const std::string& full_name, const std::string& help_description="");
    void AddHelp(char short_name, const std::string& full_name, const std::string& help_description="");
    bool Help();
    std::string HelpDescription();

private:
    BinarySearchTree<Argument> bst_;
    std::string description_;
    Node<Argument>* nodes_by_short_name_['z' - 'a' + 1] = {nullptr};
    std::vector<Argument*> positional_storage_{};
    std::string help_name_;
    bool help_called_;
    int needed_argument_count_;

    template<typename ValueType>
    ValueType GetValue(const std::string& full_name, int index=0);
    template<typename ValueType>
    Argument& AddArgument(const std::string& full_name, const std::string& param_description, char short_name='\0');

    bool ProcessValue(Argument* argument, const std::string& value);
    bool ProcessNamedArgument(const std::vector<std::string>& arg, int cur_index);
    void AddPositional(Argument* argument);
    void DeleteDefaultFromCount();
};

} // namespace ArgumentParser