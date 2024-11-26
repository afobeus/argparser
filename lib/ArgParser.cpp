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

Argument::Argument(const std::string& description) : description_(description), multi_value_(false), min_multi_value_(0) {}


Argument Argument::Default(const NodeValue& new_value) {
    default_value_ = new_value;
    return *this;
}

Argument Argument::Positional() {
    positional_storage_->push_back(this);
    return *this;
}

Argument Argument::MultiValue(size_t min_value) {
    min_multi_value_ = min_value;
    return *this;
}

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

size_t Argument::min_multi_value() const {
    return min_multi_value_;
}

bool Argument::multi_value() const {
    return multi_value_;
}

size_t Argument::arguments_count() const {
    return arguments_count_;
}

void Argument::SetPositionalStorage(std::vector<Argument*>* storage) {
    positional_storage_ = storage;
}

char Argument::short_name() {
    return short_name_;
}

std::string Argument::full_name() {
    return full_name_;
}

std::string Argument::description() {
    return description_;
}


ArgParser::ArgParser(const std::string& parser_description) : description_(parser_description) {}

bool ArgParser::Parse(const std::vector<std::string>& arg) {
    int cur_positional_index = 0;
    for (int i = 0; i < arg.size(); ++i) {
        if (arg[i].starts_with('-') and arg[i].size() > 1 and 'a' <= arg[i][1] and arg[i][1] <= 'z') {
            Node* target_node = nodes_by_short_name_[arg[i][1] - 'a'];
            if (not target_node or i + 1 >= arg.size())
                return false;
            return ProcessValue(target_node->argument, arg[i + 1]);
        }
        else if (arg[i].starts_with("--")) {
            std::string arg_name = arg[i].substr(2, arg[i].find('='));
            Node* target_node = bst_.find(arg_name);
            if (not target_node)
                return false;
            return ProcessValue(target_node->argument, arg[i].substr(arg[i].find('=') + 1));
        }
        else {
            if (cur_positional_index >= positional_storage_.size() or
            i + positional_storage_[cur_positional_index]->min_multi_value() >= arg.size())
                return false;

            int j = i + 1;
            while (ProcessValue(positional_storage_[cur_positional_index], arg[j]))
                ++j;
            if (j <= i + positional_storage_[cur_positional_index]->min_multi_value() >= arg.size())
                return false;
            i = j - 1;
        }
    }
    return true;
}

bool ArgParser::Parse(int argc, char** argv) {
    std::vector<std::string> arg(argc);
    for (int i = 0; i < argc; ++i) {
        arg[i] = argv[i];
    }
    return Parse(arg);
}

bool ArgParser::ProcessValue(Argument* argument, const std::string& value) {
    if (not argument->multi_value() and argument->arguments_count())
        return false;
    if (argument->full_name() == help_name_)
        help_called_ = true;
    NodeValue* arg_value = argument->value();

    if (std::holds_alternative<std::vector<bool>>(*arg_value))
        GetValueFromNodeValue<std::vector<bool>>(arg_value).push_back(value == "true");
    else if (std::holds_alternative<std::vector<bool>>(*arg_value))
        GetValueFromNodeValue<std::vector<bool>>(arg_value).push_back(std::stoi(value));
    else if (std::holds_alternative<std::vector<std::string>>(*arg_value))
        GetValueFromNodeValue<std::vector<std::string>>(arg_value).push_back(value);
    else
        return false;
    return true;
}

template<typename ValueType>
ValueType ArgParser::GetValue(const std::string& full_name, int index) {
    Node* found_node = bst_.find(full_name);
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
    Node* node = bst_.add(full_name);
    NodeValue value_storage = std::vector<ValueType>();
    node->argument->StoreValue(value_storage);
    node->argument->SetPositionalStorage(&positional_storage_);
    if (short_name != '\0')
        nodes_by_short_name_[short_name - 'a'] = node;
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

void ArgParser::AddHelp(const std::string &full_name, const std::string &help_description) {
    AddArgument<std::string>(full_name, help_description);
    help_name_ = full_name;
}

void ArgParser::AddHelp(char short_name, const std::string &full_name, const std::string &help_description) {
    AddArgument<std::string>(full_name, help_description, short_name);
    help_name_ = full_name;
}

std::string ArgParser::HelpDescription() {
    return std::string();
}

bool ArgParser::Help() {
    return help_called_;
}
