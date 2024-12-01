#pragma once

#include <variant>
#include <string>
#include <vector>

#define NodeValue std::variant<bool*, int*, std::string*, std::vector<bool>*, \
std::vector<int>*, std::vector<std::string>*>


template<typename ValueType>
struct Node {
    explicit Node(const std::string& key, Node* parent, Node* left, Node* right): key(key), parent(parent),
                                                                                  left(left), right(right) {}
    std::string key;
    ValueType* value;
    Node* left;
    Node* right;
    Node* parent;
};

template<typename ValueType>
class BinarySearchTree {
public:
    Node<ValueType>* find(const std::string& value) const {
        Node<ValueType>* cur_node = root;
        while (cur_node) {
            if (value == cur_node->key)
                return cur_node;
            else if (value < cur_node->key)
                cur_node = cur_node->left;
            else
                cur_node = cur_node->right;
        }
        return nullptr;
    }

    Node<ValueType>* add(const std::string& key) {
        Node<ValueType>* found_node = find(key);
        if (found_node)
            return found_node;
        if (not root)
            return root = new Node<ValueType>(key, nullptr, nullptr, nullptr);
        else {
            Node<ValueType>* prev_node = nullptr;
            Node<ValueType>* cur_node = root;
            while (cur_node) {
                prev_node = cur_node;
                if (key < cur_node->key)
                    cur_node = cur_node->left;
                else
                    cur_node = cur_node->right;
            }
            if (key < prev_node->key)
                return prev_node->left = new Node<ValueType>(key, prev_node, nullptr, nullptr);
            else
                return prev_node->right = new Node<ValueType>(key, prev_node, nullptr, nullptr);
        }
    }
private:
    Node<ValueType>* root = nullptr;
};