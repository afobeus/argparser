#include <stdexcept>
#include "ArgParser.h"

using namespace ArgumentParser;

Argument Argument::Default(const NodeValue& value) {
    default_value = value;
    return *this;
}

Argument Argument::Positional() {
    positional = true;
    return *this;
}

Argument Argument::MultiValue(int min_value) {
    multi_value = true;
    min_multi_value = min_value;
    return *this;
}

Argument::Argument(Node* node, const std::string& description) : bst_node(node), description(description),
positional(false), multi_value(false), min_multi_value(0) {}

template<typename ValueStorage>
Argument Argument::StoreValue(ValueStorage& value) {
    this->bst_node->SetValueStorage(value);
    return *this;
}

template<typename ValueStorage>
Argument Argument::StoreValues(ValueStorage &value) {
    this->bst_node->SetValueStorage(value);
    return *this;
}

ArgParser::ArgParser(const std::string& parser_description) : description(parser_description) {}

bool ArgParser::Parse(const std::vector<std::string>& arg) {

}

bool ArgParser::Parse(int argc, char** argv) {

}

template<typename ValueType>
ValueType ArgParser::GetValue(const std::string& full_name, int index) {
    Node* found_node = bst.find(full_name);
    if (auto intPtr = std::get_if<ValueType>(found_node->value)) {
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
    node->SetValueStorage(value_storage);
    if (short_name != '\0')
        nodes_by_short_name[short_name - 'a'] = node;
    return Argument{node, param_description};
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
