#include <stdexcept>
#include "ArgParser.h"

using namespace ArgumentParser;

Argument Argument::Default(const NodeValue& new_value) {
    default_value_ = new_value;
    return *this;
}

Argument Argument::Positional() {
    positional_ = true;
    return *this;
}

Argument Argument::MultiValue(int min_value) {
    multi_value_ = true;
    min_multi_value_ = min_value;
    return *this;
}

Argument::Argument(const std::string& description) : description_(description),
                                                     positional_(false), multi_value_(false), min_multi_value_(0) {}

template<typename ValueStorage>
Argument Argument::StoreValue(ValueStorage& value_storage) {
    value_ = &value_storage;
    return *this;
}

template<typename ValueStorage>
Argument Argument::StoreValues(ValueStorage &value_storage) {
    *value_ = value_storage;
    return *this;
}

NodeValue* Argument::value() {
    return value_;
}

ArgParser::ArgParser(const std::string& parser_description) : description(parser_description) {}

bool ArgParser::Parse(const std::vector<std::string>& arg) {
    for (int i = 0; i < arg.size(); ++i) {
        if (arg[i].starts_with('-') and arg[i].size() > 1 and 'a' <= arg[i][1] and arg[i][1] <= 'z') {
            Node* node = nodes_by_short_name[arg[i][1] - 'a'];
            if (not node)
                return false;

        } else if (arg[i].starts_with("--")) {

        } else {

        }
    }
    return true;
}

bool ArgParser::Parse(int argc, char** argv) {

}

template<typename ValueType>
ValueType ArgParser::GetValue(const std::string& full_name, int index) {
    Node* found_node = bst.find(full_name);
    if (auto intPtr = std::get_if<ValueType>(found_node->argument->value())) {
        return *intPtr;
    }
    throw std::invalid_argument("Tried to get wrong value type from param");
}

std::string ArgParser::GetStringValue(const std::string& full_name, int index) {
    return GetValue<std::string>(full_name, index);
}

int ArgParser::GetIntValue(const std::string& full_name, int index) {
    return GetValue<int>(full_name, index);
}

bool ArgParser::GetFlag(const std::string& full_name) {
    return GetValue<bool>(full_name);
}

template<typename ValueType>
Argument ArgParser::AddArgument(const std::string& full_name, const std::string& param_description, char short_name) {
    Node* node = bst.add(full_name);
    NodeValue value_storage = std::vector<ValueType>();
    node->argument->StoreValue(value_storage);
    if (short_name != '\0')
        nodes_by_short_name[short_name - 'a'] = node;
    return Argument{param_description};
}

Argument ArgParser::AddStringArgument(const std::string& full_name, const std::string& param_description) {
    return AddArgument<std::string>(full_name, param_description);
}

Argument ArgParser::AddStringArgument(char short_name, const std::string& full_name, const std::string& param_description) {
    return AddArgument<std::string>(full_name, param_description, short_name);
}

Argument ArgParser::AddIntArgument(const std::string &full_name, const std::string &param_description) {
    return AddArgument<std::string>(full_name, param_description);
}

Argument ArgParser::AddIntArgument(char short_name, const std::string& full_name, const std::string& param_description) {
    return AddArgument<std::string>(full_name, param_description, short_name);
}

Argument ArgParser::AddFlag(const std::string &full_name, const std::string& param_description) {
    return AddArgument<std::string>(full_name, param_description);
}

Argument ArgParser::AddFlag(char short_name, const std::string& full_name, const std::string& param_description) {
    return AddArgument<std::string>(full_name, param_description, short_name);
}
