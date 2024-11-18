#include "BinarySearchTree.h"


template<typename NodeContent>
Node<NodeContent>::Node(int value, Node* parent, Node* left, Node* right) {

}

template<typename NodeContent>
Node<NodeContent>* BinarySearchTree<NodeContent>::find(int value) const {
    Node<NodeContent>* cur_node = root;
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

template<typename NodeContent>
void BinarySearchTree<NodeContent>::add(int value) {
    if (find(value))
        return;
    if (not root)
        root = new Node<NodeContent>(value, nullptr);
    else {
        Node<NodeContent>* prev_node = nullptr;
        Node<NodeContent>* cur_node = root;
        while (cur_node) {
            prev_node = cur_node;
            if (value < cur_node->key)
                cur_node = cur_node->left;
            else
                cur_node = cur_node->right;
        }
        if (value < prev_node->key)
            prev_node->left = new Node(value, prev_node);
        else
            prev_node->right = new Node(value, prev_node);
    }
}

template<typename NodeContent>
Node<NodeContent>* BinarySearchTree<NodeContent>::min(Node<NodeContent>* node) {
    while (node->left)
        node = node->left;
    return node;
}

template<typename NodeContent>
Node<NodeContent>* BinarySearchTree<NodeContent>::max(Node<NodeContent>* node) {
    while (node->right)
        node = node->right;
    return node;
}

template<typename NodeContent>
Node<NodeContent>* BinarySearchTree<NodeContent>::next(Node<NodeContent>* node) {
    if (node->right)
        return min(node->right);
    Node<NodeContent>* par_node = node->parent;
    while (par_node and par_node->right == node and par_node->parent) {
        node = par_node;
        par_node = par_node->parent;
    }
    if (par_node and par_node->key <= node->key)
        return nullptr;
    return par_node;
}

template<typename NodeContent>
Node<NodeContent>* BinarySearchTree<NodeContent>::prev(Node<NodeContent>* node) {
    if (node->left)
        return max(node->left);
    Node<NodeContent>* par_node = node->parent;
    while (par_node and par_node->left == node and par_node->parent) {
        node = par_node;
        par_node = par_node->parent;
    }
    if (par_node and par_node->key >= node->key)
        return nullptr;
    return par_node;
}

template<typename NodeContent>
void BinarySearchTree<NodeContent>::del(Node<NodeContent>* node) {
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
        Node<NodeContent>* next_node = next(node);
        node->key = next_node->key;
        del(next_node);
    }
}