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

Argument Argument::MultiValue(int min_value=1) {
    multi_value = true;
    min_multi_value = min_value;
    return *this;
}

template<typename ValueStorage>
Argument Argument::StoreValue(ValueStorage& value) {
    this->bst_node.SetValueStorage(value);
    return *this;
}

template<typename ValueStorage>
Argument Argument::StoreValues(ValueStorage &value) {
    this->bst_node.SetValueStorage(value);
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

Argument ArgParser::AddStringArgument(const std::string &full_name, const std::string &param_description) {

}

Argument ArgParser::AddStringArgument(char short_name, const std::string &full_name, const std::string &param_description) {

}

Argument ArgParser::AddIntArgument(const std::string &full_name, const std::string &param_description) {

}

Argument ArgParser::AddIntArgument(char short_name, const std::string &full_name, const std::string &param_description) {

}

Argument ArgParser::AddFlag(const std::string &full_name, const std::string &param_description) {

}

Argument ArgParser::AddFlag(char short_name, const std::string &full_name, const std::string &param_description) {

}
