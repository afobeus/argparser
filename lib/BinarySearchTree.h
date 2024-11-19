#pragma once

#include <variant>
#include <string>
#include <vector>

#define NodeValue std::variant<bool, int, std::string, std::vector<int>>

struct Node {
    explicit Node(std::string& key, Node* parent, Node* left, Node* right);
    void SetValueStorage(NodeValue& new_value);
    void ChangeValue(NodeValue& new_value);
    std::string key;
    NodeValue* value;
    Node* left;
    Node* right;
    Node* parent;
};

class BinarySearchTree {
    Node* root;
    Node* find(std::string& value) const;
    void add(std::string& value);
    Node* min(Node* node);
    Node* max(Node* node);
    Node* next(Node* node);
    Node* prev(Node* node);
    void del(Node* node);
};