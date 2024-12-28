#pragma once

#include <cstdint>
#include <iostream>
#include <variant>
#include <string>
#include <vector>

typedef std::variant<bool*, std::vector<bool>*, \
    int*, std::vector<int>*, \
    std::string*, std::vector<std::string>*> NodeValue;


template<typename ValueType>
struct Node {
    explicit Node(const std::string& key, Node* parent, Node* left=nullptr, Node* right=nullptr):
    key(key), left(left), right(right), parent(parent), height(1) {}

    std::string key;
    ValueType value;
    Node* left;
    Node* right;
    Node* parent;
    uint32_t height;
};

template<typename ValueType>
class AvlTree {
public:
    Node<ValueType>* find(const std::string& value) const {
        Node<ValueType>* cur_node = root_;
        while (cur_node) {
            if (value == cur_node->key)
                return cur_node;
            if (value < cur_node->key)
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
        if (not root_)
            return root_ = new Node<ValueType>(key, nullptr);

        Node<ValueType>* prev_node = nullptr;
        Node<ValueType>* cur_node = root_;
        while (cur_node) {
            prev_node = cur_node;
            if (key < cur_node->key)
                cur_node = cur_node->left;
            else
                cur_node = cur_node->right;
        }

        auto* new_node = new Node<ValueType>(key, prev_node);
        if (key < prev_node->key)
            prev_node->left = new_node;
        else
            prev_node->right = new_node;
        Rebalance(prev_node);
        return new_node;
    }
private:
    Node<ValueType>* root_ = nullptr;
    uint32_t GetHeight(Node<ValueType>* node) {
        return node ? node->height : 0;
    }

    int GetBalance(Node<ValueType>* node) {
        return node ? GetHeight(node->left) - GetHeight(node->right) : 0;
    }

    void UpdateHeight(Node<ValueType>* node) {
        if (node) {
            node->height = 1 + std::max(GetHeight(node->left), GetHeight(node->right));
        }
    }

    Node<ValueType>* RotateLeft(Node<ValueType>* node) {
        Node<ValueType>* right_child = node->right;
        node->right = right_child->left;
        right_child->left = node;

        right_child->parent = node->parent;
        node->parent = right_child;
        if (node->right)
            node->right->parent = node;

        UpdateHeight(node);
        UpdateHeight(right_child);
        return right_child;
    }

    Node<ValueType>* RotateRight(Node<ValueType>* node) {
        Node<ValueType>* left_child = node->left;
        node->left = left_child->right;
        left_child->right = node;

        left_child->parent = node->parent;
        node->parent = left_child;
        if (node->left)
            node->left->parent = node;

        UpdateHeight(node);
        UpdateHeight(left_child);
        return left_child;
    }

    void UpdateParent(Node<ValueType>* node, Node<ValueType>* new_node) {
        if (new_node->parent and new_node->parent->left == node)
            new_node->parent->left = new_node;
        else if (new_node->parent)
            new_node->parent->right = new_node;
    }

    void Rebalance(Node<ValueType>* node) {
        while (node) {
            UpdateHeight(node);
            int balance = GetBalance(node);

            if (balance == 2) {
                if (GetBalance(node->left) == -1) {
                    node->left = RotateLeft(node->left);
                }
                Node<ValueType>* new_root = RotateRight(node);
                UpdateParent(node, new_root);
                if (node == root_) root_ = new_root;
            } else if (balance == -2) {
                if (GetBalance(node->right) == 1) {
                    node->right = RotateRight(node->right);
                }
                Node<ValueType>* new_root = RotateLeft(node);
                UpdateParent(node, new_root);
                if (node == root_) root_ = new_root;
            }

            node = node->parent;
        }
    }
};