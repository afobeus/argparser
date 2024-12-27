#pragma once

#include <cstdint>
#include <variant>
#include <string>
#include <vector>

#define NodeValue std::variant<bool*, std::vector<bool>*, \
    int*, std::vector<int>*, \
    std::string*, std::vector<std::string>*>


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
        Node<ValueType>* cur_node = root;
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
        if (not root)
            return root = new Node<ValueType>(key, nullptr);

        Node<ValueType>* prev_node = nullptr;
        Node<ValueType>* cur_node = root;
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
        rebalance(prev_node);
        return new_node;
    }
private:
    Node<ValueType>* root = nullptr;
    int getHeight(Node<ValueType>* node) {
        return node ? node->height : 0;
    }

    int getBalance(Node<ValueType>* node) {
        return node ? getHeight(node->left) - getHeight(node->right) : 0;
    }

    void updateHeight(Node<ValueType>* node) {
        if (node) {
            node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
        }
    }

    void rotateLeft(Node<ValueType>*& node) {
        Node<ValueType>* rightChild = node->right;
        if (node->right)
            node->right = rightChild->left;
        if (rightChild->left) {
            rightChild->left->parent = node;
        }
        rightChild->left = node;

        rightChild->parent = node->parent;
        if (!node->parent) {
            root = rightChild;
        } else if (node == node->parent->left) {
            node->parent->left = rightChild;
        } else {
            node->parent->right = rightChild;
        }
        node->parent = rightChild;

        updateHeight(node);
        updateHeight(rightChild);
    }

    void rotateRight(Node<ValueType>*& node) {
        Node<ValueType>* leftChild = node->left;
        if (node->left)
            node->left = leftChild->right;
        if (leftChild->right) {
            leftChild->right->parent = node;
        }
        leftChild->right = node;

        leftChild->parent = node->parent;
        if (!node->parent) {
            root = leftChild;
        } else if (node == node->parent->right) {
            node->parent->right = leftChild;
        } else {
            node->parent->left = leftChild;
        }
        node->parent = leftChild;

        updateHeight(node);
        updateHeight(leftChild);
    }

    void rebalance(Node<ValueType>* node) {
        while (node) {
            updateHeight(node);
            int balance = getBalance(node);

            if (balance > 1) {
                if (getBalance(node->left) < 0) {
                    rotateRight(node->left);
                }
                rotateRight(node);
            } else if (balance < -1) {
                if (getBalance(node->right) > 0) {
                    rotateLeft(node->right);
                }
                rotateLeft(node);
            }

            node = node->parent;
        }
    }
};