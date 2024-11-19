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

template<typename ValueStorage>
Argument Argument::StoreValue(ValueStorage& value) {
    this->bst_node.SetValueStorage(value);
    return *this;
}

template<typename ValueStorage>
Argument Argument::StoreValues(ValueStorage &value) {

}

ArgParser::ArgParser(const std::string& description) {

}

bool ArgParser::Parse(const std::vector<std::string>& arg) {

}

bool ArgParser::Parse(int argc, char** argv) {

}

std::string ArgParser::GetStringValue(const std::string& full_name) {

}

int ArgParser::GetIntValue(const std::string& full_name) {

}

bool ArgParser::GetFlag(const std::string& full_name) {

}

Argument ArgParser::AddStringArgument(const std::string &full_name, const std::string &description) {

}

Argument ArgParser::AddStringArgument(char short_name, const std::string &full_name, const std::string &description) {

}

Argument ArgParser::AddIntArgument(const std::string &full_name, const std::string &description) {

}

Argument ArgParser::AddIntArgument(char short_name, const std::string &full_name, const std::string &description) {

}

Argument ArgParser::AddFlag(const std::string &full_name, const std::string &description) {

}

Argument ArgParser::AddFlag(char short_name, const std::string &full_name, const std::string &description) {

}
