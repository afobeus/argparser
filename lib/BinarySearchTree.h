#pragma once

#include <variant>
#include <string>
#include <vector>

#define NodeValue std::variant<bool*, int*, std::string*, std::vector<bool>*, \
std::vector<int>*, std::vector<std::string>*>


class Argument {
public:
    explicit Argument(const std::string& description);

    template<typename ValueStorage>
    Argument StoreValue(ValueStorage& value_storage) {
        value_ = &value_storage;
        return *this;
    }

    template<typename ValueStorage>
    Argument StoreValues(ValueStorage& value_storage) {
        return StoreValue(value_storage);
    }

    void SetPositionalStorage(std::vector<Argument*>* storage);

    Argument Default(const NodeValue& value);
    Argument Positional();
    Argument MultiValue(size_t min_value=1);

    NodeValue* value();
    bool multi_value() const;
    size_t min_multi_value() const;
    size_t arguments_count() const;
    char short_name();
    std::string full_name();
    std::string description();
private:
    int gusar = 2;
    NodeValue value_ = &gusar;
    NodeValue default_value_{};
    char short_name_;
    std::string full_name_;
    std::string description_;
    std::vector<Argument*>* positional_storage_;
    bool multi_value_;
    size_t min_multi_value_;
    int arguments_count_;
};

struct Node {
    explicit Node(const std::string& key, Node* parent, Node* left, Node* right);
    std::string key;
    Argument* argument;
    Node* left;
    Node* right;
    Node* parent;
};

class BinarySearchTree {
public:
    Node* find(const std::string& value) const;
    Node* add(const std::string& key);
    Node* min(Node* node);
    Node* next(Node* node);
    void del(Node* node);
private:
    Node* root = nullptr;
};