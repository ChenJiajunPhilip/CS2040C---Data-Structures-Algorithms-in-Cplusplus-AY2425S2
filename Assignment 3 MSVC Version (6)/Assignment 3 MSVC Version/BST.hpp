#pragma once
#ifndef TREE_H
#define TREE_H

#include <algorithm>
#include <cassert>
#include <functional>
#include <string>

using std::string;

template <typename T>
std::string my_to_string(const T& t) {
    return std::to_string(t);
}

template <>
std::string my_to_string(const std::string& t) {
    return "\"" + t + "\"";
}

template <typename T> struct Node {
    T element;
    int height;
    Node<T>* left;
    Node<T>* right;

    Node(T element)
        : element{ element }, height{ 0 }, left{ nullptr }, right{ nullptr } {
    }
    Node(T element, int height)
        : element{ element }, height{ height }, left{ nullptr }, right{ nullptr } {
    }
};

template <typename T> class Tree {
private:
    size_t m_size;
    Node<T>* m_root;

    // Declare _insert before using it
    Node<T>* _insert(Node<T>* current, T x); // Declaration

    // Declare _successor
    Node<T>* _successor(Node<T>* current, T element);

public:
    // Constructor
    Tree();

    // Rule of three:
    // If a class requires a user-defined destructor, a user-defined copy
    // constructor, or a user-defined copy assignment operator, it almost
    // certainly requires all three.

    // Destructor
    ~Tree();

    // Returns a pointer to the root
    Node<T>* root();

    // Checks whether the tree is empty
    bool empty() const;

    // Returns the number of elements
    size_t size() const;

    // Returns the height of the tree
    int height() const;

    // Inserts the specified element
    void insert(T element);

    // Checks whether the container contains the specified element
    bool contains(T element) const;

    // Returns the maximum element
    T max() const;

    // Returns the minimum element
    T min() const;

    // Returns the successor of the specified element
    T successor(T element);

    // Convert each element in the tree to string in pre-order.
    string pre_order();

    // Convert each element in the tree to string in order.
    string in_order();

    // Convert each element in the tree to string in post-order.
    string post_order();

    // Returns a string equivalent of the tree
    string to_string(bool with_height = true) const;

    int nodeHeight(Node<T>* node);

    int getBalance(Node<T>* node);

    Node<T>* left_rotation(Node<T>* v);

    Node<T>* right_rotation(Node<T>* v);

private:
    string m_to_string(bool with_height, Node<T>* node, int ident) const {
        string res;
        if (node == nullptr) {
            return res;
        }
        if (node->right != nullptr) {
            res += m_to_string(with_height, node->right, ident + 2);
        }
        for (int i = 0; i < ident; i++) {
            res += " ";
        }
        res += my_to_string(node->element);
        if (with_height) {
            res += "(h=" + my_to_string(node->height) + ")";
        }
        res += "\n";
        if (node->left != nullptr) {
            res += m_to_string(with_height, node->left, ident + 2);
        }
        return res;
    }



};

// Constructor
template <typename T> Tree<T>::Tree() {
    m_root = nullptr;
    // TODO: Implement this method
}

// Destructor
template <typename T> Tree<T>::~Tree() {
    // TODO: Implement this method
}

// Returns a pointer to the root
template <typename T> Node<T>* Tree<T>::root() {
    // TODO: Implement this method
    return nullptr;
}

// Checks whether the tree is empty
template <typename T> bool Tree<T>::empty() const {
    // TODO: Implement this method
    return (m_size==0);
}

// Returns the number of elements
template <typename T> size_t Tree<T>::size() const {
    // TODO: Implement this method
    return m_size;
}

template <typename T> 
string Tree<T>::to_string(bool with_height) const {
    return m_to_string(with_height, m_root, 0);
}


// Returns the height of the tree
template <typename T> int Tree<T>::height() const {
    // TODO: Implement this method
    return m_root == nullptr ? -1 :m_root->height;
}

template <typename T> int Tree<T>::nodeHeight(Node<T>* node) {
    return node == nullptr ? -1 : node->height;
}

template <typename T> int Tree<T>::getBalance(Node<T>* node) {
    return node == nullptr ? 0 : nodeHeight(node->left) - nodeHeight(node->right);
}

template <class T> Node<T>* Tree<T>::left_rotation(Node<T>* v) {
    Node<T>* w = v->right;
    v->right = w->left;
    w->left = v;
    return w;
}



// Implementation of insert
template <class T> Node<T>* Tree<T>::_insert(Node<T>* current, T x) {
    if (current->element > x) {
        if (current->left)
            current->left = _insert(current->left, x);
        else
            current->left = new Node<T>(x);
    }
    else if (x > current->element) {
        // try it yourself
        if (current->right)
            current->right = _insert(current->right, x);
        else
            current->right = new Node<T>(x);
    }
    else return current;
    current->height = std::max(nodeHeight(current->left), nodeHeight(current->right)) + 1;
    //alternatively:
    //int x = nodeHeight(current->left);
    //int y = nodeHeight(current->right);
    //current->height = x > y ? x + 1 : y + 1;
    if (getBalance(current) > 1) {//left heavy
        if getBalance(current->left) < -1
            current->left = left_rotation(current->left);

        return right_rotation(current);
    }
    if (getBalance(current) < -1) {//right heavy
        if getBalance(current->right) > 1
            current->right = right_rotation(current->right);
        return left_rotation(current);
    }
    //if balanced, no need do balalncing, just return current
        return current;
}



// Inserts an element
template <typename T> void Tree<T>::insert(T element) {
    if (m_root == nullptr) {
        m_root = new Node<T>(element);
    }
    else {
        _insert(m_root, element);
    }
}

// Checks whether the container contains the specified element
template <typename T> bool Tree<T>::contains(T element) const {
    // TODO: Implement this method
    Node<T>* current = m_root;
    while (current) {
        if (current->element == element)
            return true;
        else if (element > current->element)
            current = current->right;
        else
            current = current->left;
    }
    return false;
}

// Returns the maximum element
template <typename T> T Tree<T>::max() const {
    // TODO: Implement this method
    Node<T>* current = m_root;
    while (current->right)
        current = current->right;
    return current->element;
    //throw std::runtime_error("not implemented");
}

// Returns the minimum element
template <typename T> T Tree<T>::min() const {
    // TODO: Implement this method
    Node<T>* current = m_root;
    while (current->left)
        current = current->left;
    return current->element;
    //throw std::runtime_error("not implemented");
}

template <typename T> Node<T>* Tree<T>::_successor(Node<T>* current, T element) {
    if (current == nullptr) {
        return nullptr;
    }

    if (current->element <= element) {
        return _successor(current->right, element);
    }
    else {
        Node<T>* leftSucc = _successor(current->left, element);
        return (leftSucc != nullptr) ? leftSucc : current;
    }
}

// Returns the successor of the specified element
template <typename T> T Tree<T>::successor(T element) {
    // TODO: Implement this method
    Node<T>* n_node = _successor(m_root, element);
    if n_node == nullptr throw std::out_of_range("msg");
    return n_node->element;
}

template <typename T>
string _pre_order(Node<T>* node) {
    return my_to_string(node->element)
        + (node->left == nullptr ? "" : " " + _pre_order(node->left))
        + (node->right == nullptr ? "" : " " + _pre_order(node->right));
}

template <typename T>
string Tree<T>::pre_order() {
    if (m_root == nullptr) {
        return "";
    }
    return _pre_order(m_root);
}

template <typename T>
string Tree<T>::in_order() {
    // TODO: Implement this method
    if (m_root == nullptr) {
        return "";
    }

    return "";
}

template <typename T>
string Tree<T>::post_order() {
    // TODO: Implement this method
    return "";
}

#endif