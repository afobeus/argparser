#pragma once

#include <variant>
#include <string>
#include <vector>

#define NodeValue std::variant<std::monostate, bool, int, std::string, std::vector<bool>, \
std::vector<int>, std::vector<std::string>>

struct Node {
    explicit Node(const std::string& key, Node* parent, Node* left, Node* right);
    void SetValueStorage(NodeValue& new_value);
    void ChangeValue(NodeValue& new_value) const;
    std::string key;
    NodeValue* value;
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