#pragma once

#include <variant>
#include <string>
#include <vector>

#define NodeValue std::variant<bool, int, std::string, std::vector<bool>, \
std::vector<int>, std::vector<std::string>>


class Argument {
public:
    explicit Argument(const std::string& description);

    template<typename ValueStorage>
    Argument StoreValue(ValueStorage& value);
    template<typename ValueStorage>
    Argument StoreValues(ValueStorage& value);
    void SetPositionalStorage(std::vector<Argument*>* storage);

    Argument Default(const NodeValue& value);
    Argument Positional();
    Argument MultiValue(int min_value=1);

    NodeValue* value();
    bool multi_value() const;
    int min_multi_value() const;
    int arguments_count() const;
private:
    NodeValue* value_{};
    NodeValue default_value_{};
    std::string description_;
    std::vector<Argument*>* positional_storage_;
    bool multi_value_;
    int min_multi_value_;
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
    static Node* min(Node* node);
    static Node* next(Node* node);
    void del(Node* node);
private:
    Node* root = nullptr;
};