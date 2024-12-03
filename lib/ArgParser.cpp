#include <stdexcept>
#include "ArgParser.h"
#include "BinarySearchTree.h"


using namespace ArgumentParser;

Argument::Argument(const std::string& full_name, const std::string& description, char short_name, ArgParser* parser) :
full_name_(full_name), description_(description), short_name_(short_name), multi_value_(false),
min_multi_value_(0), arguments_count_(0), parser_(parser), is_default_(false) {}

Argument& Argument::Positional() {
    parser_->AddPositional(this);
    return *this;
}

Argument& Argument::MultiValue(size_t min_value) {
    multi_value_ = true;
    min_multi_value_ = min_value;
    return *this;
}

NodeValue* Argument::value() {
    return &value_;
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

char Argument::short_name() {
    return short_name_;
}

std::string Argument::full_name() {
    return full_name_;
}

std::string Argument::description() {
    return description_;
}

void Argument::CallDelDefault() {
    parser_->DeleteDefaultFromCount();
}

void Argument::increase_arguments_count() {
    ++arguments_count_;
}

bool Argument::is_default() {
    return is_default_;
}

ArgParser::ArgParser(const std::string& parser_description) : description_(parser_description),
help_called_(false), needed_argument_count_(0) {}

bool ArgParser::ProcessNamedArgument(const std::vector<std::string>& arg, int cur_index) {
    Argument* argument;
    std::string value;

    size_t equal_pos = arg[cur_index].find('=');
    if (equal_pos != std::string::npos) {
        value = arg[cur_index].substr(equal_pos + 1, arg[cur_index].size() - equal_pos - 1);
    } else {
        if (cur_index + 1 < arg.size())
            value = arg[cur_index + 1];
    }
    if (arg[cur_index].starts_with("--")) {
        std::string arg_name = arg[cur_index].substr(2, arg[cur_index].find('=') - 2);
        argument = &bst_.find(arg_name)->value;
    }
    else {
        argument = &nodes_by_short_name_[arg[cur_index][1] - 'a']->value;
    }
    if (argument->arguments_count() == 0 and not argument->is_default() and not argument->multi_value())
        --needed_argument_count_;
    if (argument->multi_value() and not argument->is_default() and argument->arguments_count() >= argument->min_multi_value())
        --needed_argument_count_;
    return ProcessValue(argument, value);
}

bool ArgParser::Parse(const std::vector<std::string>& arg) {
    int cur_positional_index = 0;
    for (int i = 1; i < arg.size(); ++i) {
        if (arg[i].starts_with('-') and arg[i].size() > 1 and not ('0' <= arg[i][1] and arg[i][1] <= '9')) {
            ProcessNamedArgument(arg, i);
        } else {
            if (cur_positional_index >= positional_storage_.size() or
            i + positional_storage_[cur_positional_index]->min_multi_value() >= arg.size())
                return false;

            int j = i + 1;
            --needed_argument_count_;
            while (ProcessValue(positional_storage_[cur_positional_index], arg[j])) {
                ++j;
                positional_storage_[cur_positional_index]->increase_arguments_count();
            }
            if (j <= i + positional_storage_[cur_positional_index]->min_multi_value() >= arg.size())
                return false;
            i = j - 1;
        }
    }
    return help_called_ or needed_argument_count_ <= 0;
}

bool ArgParser::Parse(int argc, char** argv) {
    std::vector<std::string> arg(argc - 1);
    for (int i = 0; i < argc; ++i) {
        arg[i - 1] = std::string(argv[i]);
    }
    return Parse(arg);
}

bool ArgParser::ProcessValue(Argument* argument, const std::string& value) {
    if (not argument->multi_value() and argument->arguments_count())
        return false;
    if (argument->full_name() == help_name_)
        help_called_ = true;
    NodeValue* arg_value = argument->value();
    argument->increase_arguments_count();

    if (std::holds_alternative<bool*>(*arg_value))
        *std::get<bool*>(*arg_value) = value == "true" or value == "1";
    else if (std::holds_alternative<int*>(*arg_value))
        *std::get<int*>(*arg_value) = std::stoi(value);
    else if (std::holds_alternative<std::string*>(*arg_value))
        *std::get<std::string*>(*arg_value) = value;
    else if (std::holds_alternative<std::vector<bool>*>(*arg_value))
        std::get<std::vector<bool>*>(*arg_value)->push_back(value == "true" or value == "1");
    else if (std::holds_alternative<std::vector<int>*>(*arg_value))
        std::get<std::vector<int>*>(*arg_value)->push_back(std::stoi(value));
    else if (std::holds_alternative<std::vector<std::string>*>(*arg_value))
        std::get<std::vector<std::string>*>(*arg_value)->push_back(value);
    else
        return false;
    return true;
}

template<typename ValueType>
ValueType ArgParser::GetValue(const std::string& full_name, int index) {
    Node<Argument>* found_node = bst_.find(full_name);
    if (std::holds_alternative<ValueType*>(*found_node->value.value()))
        return *std::get<ValueType*>(*found_node->value.value());
    return (*std::get<std::vector<ValueType>*>(*found_node->value.value()))[index];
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
Argument& ArgParser::AddArgument(const std::string& full_name, const std::string& param_description, char short_name) {
    Node<Argument>* node = bst_.add(full_name);
    if (short_name != '\0')
        nodes_by_short_name_[short_name - 'a'] = node;
    node->value = Argument(full_name, param_description, short_name, this);
    auto* value_storage = new std::vector<ValueType>{};
    node->value.StoreValues(*value_storage);
    ++needed_argument_count_;
    return node->value;
}

Argument& ArgParser::AddStringArgument(const std::string& full_name, const std::string& param_description) {
    return AddArgument<std::string>(full_name, param_description);
}

Argument& ArgParser::AddStringArgument(char short_name, const std::string& full_name, const std::string& param_description) {
    return AddArgument<std::string>(full_name, param_description, short_name);
}

Argument& ArgParser::AddIntArgument(const std::string &full_name, const std::string &param_description) {
    return AddArgument<int>(full_name, param_description);
}

Argument& ArgParser::AddIntArgument(char short_name, const std::string& full_name, const std::string& param_description) {
    return AddArgument<int>(full_name, param_description, short_name);
}

Argument& ArgParser::AddFlag(const std::string &full_name, const std::string& param_description) {
    return AddArgument<bool>(full_name, param_description);
}

Argument& ArgParser::AddFlag(char short_name, const std::string& full_name, const std::string& param_description) {
    return AddArgument<bool>(full_name, param_description, short_name);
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

void ArgParser::AddPositional(Argument* argument) {
    positional_storage_.push_back(argument);
}

void ArgParser::DeleteDefaultFromCount() {
    --needed_argument_count_;
}
