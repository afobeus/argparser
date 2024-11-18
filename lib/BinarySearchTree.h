#pragma once

template<typename NodeContent>

class Node {
    NodeContent value;
    Node* left;
    Node* right;
    Node* parent;

    explicit Node(int value, Node* parent, Node* left= nullptr, Node* right= nullptr);
};

template<typename NodeContent>

class BinarySearchTree {
    Node<NodeContent>* root;

    Node<NodeContent>* find(int value) const;
    void add(int value);
    Node<NodeContent>* min(Node<NodeContent>* node);
    Node<NodeContent>* max(Node<NodeContent>* node);
    Node<NodeContent>* next(Node<NodeContent>* node);
    Node<NodeContent>* prev(Node<NodeContent>* node);
    void del(Node<NodeContent>* node);
};