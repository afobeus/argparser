#include <stdexcept>
#include "ArgParser.h"
#include "BinarySearchTree.h"


using namespace ArgumentParser;

template<typename ValueType>
ValueType GetValueFromNodeValue(NodeValue* value) {
    if (auto intPtr = std::get_if<ValueType>(value)) {
        return *intPtr;
    }
    throw std::invalid_argument("Tried to get wrong value type from param");
}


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

bool Argument::multi_value() const {
    return multi_value_;
}

int Argument::arguments_count() const {
    return arguments_count_;
}

ArgParser::ArgParser(const std::string& parser_description) : description(parser_description) {}

bool ArgParser::Parse(const std::vector<std::string>& arg) {
    for (int i = 0; i < arg.size(); ++i) {
        if (arg[i].starts_with('-') and arg[i].size() > 1 and 'a' <= arg[i][1] and arg[i][1] <= 'z') {
            Node* target_node = nodes_by_short_name[arg[i][1] - 'a'];
            if (not target_node or i + 1 >= arg.size())
                return false;
            ProcessValue(target_node, arg[i + 1]);
        } else if (arg[i].starts_with("--")) {
            std::string arg_name = arg[i].substr(2, arg[i].find('='));
            Node* target_node = bst.find(arg_name);
            if (not target_node)
                return false;
            ProcessValue(target_node, arg[i].substr(arg[i].find('=') + 1));
        } else {

        }
    }
    return true;
}

bool ArgParser::Parse(int argc, char** argv) {

}

bool ArgParser::ProcessValue(Node* target_node, const std::string& value) {
    if (not target_node->argument->multi_value() and target_node->argument->arguments_count())
        return false;
    if (std::holds_alternative<std::vector<bool>>(*target_node->argument->value()))
        GetValueFromNodeValue<std::vector<bool>>(target_node->argument->value()).push_back(value == "true");
    else if (std::holds_alternative<std::vector<bool>>(*target_node->argument->value()))
        GetValueFromNodeValue<std::vector<bool>>(target_node->argument->value()).push_back(std::stoi(value));
    else if (std::holds_alternative<std::vector<std::string>>(*target_node->argument->value()))
        GetValueFromNodeValue<std::vector<std::string>>(target_node->argument->value()).push_back(value);
    else
        return false;
    return true;
}

template<typename ValueType>
ValueType ArgParser::GetValue(const std::string& full_name, int index) {
    Node* found_node = bst.find(full_name);
    return GetValueFromNodeValue<ValueType>(found_node->argument->value());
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
