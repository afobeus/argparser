#include "Argument.h"
#include "ArgParser.h"

using namespace ArgumentParser;

Argument::Argument(const std::string& full_name, const std::string& description, char short_name, ArgParser* parser) :
full_name_(full_name), description_(description), short_name_(short_name), min_multi_value_(0),
arguments_count_(0), parser_(parser), multi_value_(false), is_default_(false), is_flag_(false) {}

Argument& Argument::Positional() {
    parser_->AddPositional(this);
    return *this;
}

Argument& Argument::MultiValue(const size_t min_value) {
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

char Argument::short_name() const {
    return short_name_;
}

std::string Argument::full_name() {
    return full_name_;
}

std::string Argument::description() {
    return description_;
}

void Argument::CallDelDefault() const {
    parser_->DeleteDefaultFromCount();
}

void Argument::SetFlag() {
    is_flag_ = true;
}

void Argument::increase_arguments_count() {
    ++arguments_count_;
}

bool Argument::is_default() const {
    return is_default_;
}

bool Argument::is_flag() const {
    return is_flag_;
}
