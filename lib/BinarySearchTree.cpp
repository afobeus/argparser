#include "BinarySearchTree.h"


Node::Node(const std::string& key, Node* parent, Node* left, Node* right) : key(key), value(), parent(parent),
left(left), right(right) {}

void Node::SetValueStorage(NodeValue& new_value) {
    value = &new_value;
}

void Node::ChangeValue(NodeValue& new_value) const {
    *value = new_value;
}

Node* BinarySearchTree::find(const std::string& value) const {
    Node* cur_node = root;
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

Node* BinarySearchTree::add(const std::string& key) {
    Node* found_node = find(key);
    if (found_node)
        return found_node;
    if (not root)
        return root = new Node(key, nullptr, nullptr, nullptr);
    else {
        Node* prev_node = nullptr;
        Node* cur_node = root;
        while (cur_node) {
            prev_node = cur_node;
            if (key < cur_node->key)
                cur_node = cur_node->left;
            else
                cur_node = cur_node->right;
        }
        if (key < prev_node->key)
            return prev_node->left = new Node(key, prev_node, nullptr, nullptr);
        else
            return prev_node->right = new Node(key, prev_node, nullptr, nullptr);
    }
}

Node* BinarySearchTree::min(Node* node) {
    while (node->left)
        node = node->left;
    return node;
}

Node* BinarySearchTree::next(Node* node) {
    if (node->right)
        return min(node->right);
    Node* par_node = node->parent;
    while (par_node and par_node->right == node and par_node->parent) {
        node = par_node;
        par_node = par_node->parent;
    }
    if (par_node and par_node->key <= node->key)
        return nullptr;
    return par_node;
}

void BinarySearchTree::del(Node* node) {
    if (not node)
        return;
    if (not node->left and not node->right) {
        if (node->parent and node->parent->left == node)
            node->parent->left = nullptr;
        else if (node->parent)
            node->parent->right = nullptr;
        if (node == root)
            root = nullptr;
        delete node;
    } else if (not node->left) {
        if (node == root)
            root = node->right;
        else if (node->parent->left == node)
            node->parent->left = node->right;
        else
            node->parent->right = node->right;
        node->right->parent = node->parent;
        delete node;
    } else if (not node->right) {
        if (node == root)
            root = node->left;
        else if (node->parent->left == node)
            node->parent->left = node->left;
        else
            node->parent->right = node->left;
        node->left->parent = node->parent;
        delete node;
    } else {
        Node* next_node = next(node);
        node->key = next_node->key;
        del(next_node);
    }
}