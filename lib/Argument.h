#pragma once

#include "AvlTree.h"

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
    bool is_default() const;
    bool is_flag() const;

    size_t min_multi_value() const;
    size_t arguments_count() const;

    std::string full_name();
    std::string description();

    void increase_arguments_count();
    void CallDelDefault() const;
    void SetFlag();
    char short_name() const;

private:
    NodeValue value_;

    bool multi_value_;
    bool is_default_;
    bool is_flag_;

    size_t min_multi_value_;
    size_t arguments_count_;

    std::string full_name_;
    std::string description_;

    ArgParser* parser_;
    char short_name_;
};

}