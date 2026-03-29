#pragma once

#include <iostream>
using namespace std;

template <class T>
class BinarySearchTree;

template <class T>
class TreeNode {
private:
    T _item;
    TreeNode<T>* _left;
    TreeNode<T>* _right;
    int _height;
    int _weight; // new addition
public:
    TreeNode(T x) { _left = _right = NULL; _item = x; _height = 0; _weight = 1; };

    friend BinarySearchTree<T>;
};

template <class T>
class BinarySearchTree {
protected:
    int _size;
    TreeNode<T>* _root;
    void _printTree(int indent, TreeNode<T>*, bool withHeightAndWeight);

    // The following functions are optional for you to implement. 
    TreeNode<T>* _insert(TreeNode<T>* current, T x);
    void _inOrderPrint(TreeNode<T>*);
    void _postOrderPrint(TreeNode<T>*);
    void _preOrderPrint(TreeNode<T>*);
    TreeNode<T>* _rightRotation(TreeNode<T>*);
    TreeNode<T>* _leftRotation(TreeNode<T>*);
    TreeNode<T>* _searchMax(TreeNode<T>*);
    TreeNode<T>* _searchMin(TreeNode<T>*);
    TreeNode<T>* _search(TreeNode<T>*, T);
    void _destroySubTree(TreeNode<T>*);

    // Helper functions for AVL balancing
    int _getHeight(TreeNode<T>* node);
    int _getBalanceFactor(TreeNode<T>* node);
    TreeNode<T>* _rotateRight(TreeNode<T>* y);
    TreeNode<T>* _rotateLeft(TreeNode<T>* x);

public:
    BinarySearchTree() { _root = NULL; _size = 0; }
    ~BinarySearchTree();
    int size() { return _size; };
    void insert(T);
    void printTree(bool withHeightAndWeight = 1);
    void inOrderPrint();
    void postOrderPrint();
    void preOrderPrint();
    T searchMax() { return T(); };
    T searchMin() { return T(); };
    bool exist(T x) { return T(); };
    T search(T x) { return T(); };
    T successor(T);

    int rank(const T& x);
    T select(int rank);

};



template <class T>
void BinarySearchTree<T>::insert(T x)
{
    _root = _root ? _insert(_root, x) : new TreeNode<T>(x);
    if (_size == 0) _size++;
}

template <class T>
void BinarySearchTree<T>::_printTree(int indent, TreeNode<T>* node, bool withHeightAndWeight) {

    if (!node)
        return;

    if (node->_right)
        _printTree(indent + 2, node->_right, withHeightAndWeight);
    for (int i = 0; i < indent; i++)
        cout << "  ";
    cout << node->_item;
    if (withHeightAndWeight)
        cout << "(h=" << node->_height << ",w=" << node->_weight << ")";
    cout << endl;
    if (node->_left)
        _printTree(indent + 2, node->_left, withHeightAndWeight);


};

template <class T>
void BinarySearchTree<T>::printTree(bool withHeightAndWeight) {
    _printTree(0, _root, withHeightAndWeight);
}


template <class T>
void BinarySearchTree<T>::preOrderPrint() {

    _preOrderPrint(_root);
    cout << endl;
}


template <class T>
void BinarySearchTree<T>::_preOrderPrint(TreeNode<T>* node) {
    if (!node) return;
    cout << node->_item << " ";
    _preOrderPrint(node->_left);
    _preOrderPrint(node->_right);
}


template <class T>
void BinarySearchTree<T> ::_destroySubTree(TreeNode<T>* node)
{
    if (node->_left)
        _destroySubTree(node->_left);
    if (node->_right)
        _destroySubTree(node->_right);
    delete node;
}

template <class T>
BinarySearchTree<T> :: ~BinarySearchTree()
{
    if (_root)
        _destroySubTree(_root);
}



template <class T>
void BinarySearchTree<T>::inOrderPrint() {
}


template <class T>
void BinarySearchTree<T>::_inOrderPrint(TreeNode<T>* node) {
}


template <class T>
void BinarySearchTree<T>::postOrderPrint() {
}


template <class T>
void BinarySearchTree<T>::_postOrderPrint(TreeNode<T>* node) {
}

template <class T>
TreeNode<T>* BinarySearchTree<T>::_insert(TreeNode<T>* current, T x) {
    // Normal BST insertion
    if (current == NULL) {
        _size++;
        return new TreeNode<T>(x);
    }

    if (x < current->_item)
        current->_left = _insert(current->_left, x);
    else if (x > current->_item)
        current->_right = _insert(current->_right, x);
    else
        return current; // Duplicate items not allowed

    // Update height and weight
    current->_height = max(_getHeight(current->_left), _getHeight(current->_right)) + 1;

    current->_weight = 1;
    if (current->_left) current->_weight += current->_left->_weight;
    if (current->_right) current->_weight += current->_right->_weight;

    // Get balance factor to check if this node became unbalanced
    int balance = _getBalanceFactor(current);

    // Left Left Case
    if (balance > 1 && x < current->_left->_item)
        return _rotateRight(current);

    // Right Right Case
    if (balance < -1 && x > current->_right->_item)
        return _rotateLeft(current);

    // Left Right Case
    if (balance > 1 && x > current->_left->_item) {
        current->_left = _rotateLeft(current->_left);
        return _rotateRight(current);
    }

    // Right Left Case
    if (balance < -1 && x < current->_right->_item) {
        current->_right = _rotateRight(current->_right);
        return _rotateLeft(current);
    }

    return current;
}

template <class T>
TreeNode<T>* BinarySearchTree<T>::_searchMax(TreeNode<T>* current) {
    return current;
}


template <class T>
TreeNode<T>* BinarySearchTree<T>::_searchMin(TreeNode<T>* current) {
    return current;
}

template <class T>
TreeNode<T>* BinarySearchTree<T>::_search(TreeNode<T>* current, T x) {
    return NULL;
}


template <class T>
T BinarySearchTree<T>::successor(T x)
{
    return T();
}

template <class T>
TreeNode<T>* BinarySearchTree<T>::_leftRotation(TreeNode<T>* node)
{
    return node;
}

template <class T>
TreeNode<T>* BinarySearchTree<T>::_rightRotation(TreeNode<T>* node)
{
    return node;
}

template <class T>
int BinarySearchTree<T>::rank(const T& x)
{
    int rankCount = 0;
    TreeNode<T>* current = _root;

    while (current != NULL) {
        if (current->_item > x) {
            // Move to left subtree
            current = current->_left;
        }
        else if (current->_item < x) {
            // Add weight of left subtree + 1 for current node
            rankCount += (current->_left ? current->_left->_weight : 0) + 1;
            // Move to right subtree
            current = current->_right;
        }
        else {
            // Found the item, add left subtree weight + 1 for current
            return rankCount + (current->_left ? current->_left->_weight : 0) + 1;
        }
    }

    // Item not found
    return -1;
}

template <class T>
T BinarySearchTree<T>::select(int rank)
{
    if (rank < 1 || rank > _size)
        return T(); // Invalid rank

    TreeNode<T>* current = _root;

    while (current != NULL) {
        int leftSize = current->_left ? current->_left->_weight : 0;
        int currentRank = leftSize + 1;

        if (rank == currentRank) {
            // Found the element with the requested rank
            return current->_item;
        }
        else if (rank < currentRank) {
            // The element with requested rank is in the left subtree
            current = current->_left;
        }
        else {
            // The element is in the right subtree; adjust rank
            rank -= currentRank;
            current = current->_right;
        }
    }

    return T(); // Should not reach here if rank is valid
}

// Helper functions for AVL balancing
template <class T>
int BinarySearchTree<T>::_getHeight(TreeNode<T>* node) {
    if (node == NULL) return -1;
    return node->_height;
}

template <class T>
int BinarySearchTree<T>::_getBalanceFactor(TreeNode<T>* node) {
    if (node == NULL) return 0;
    return _getHeight(node->_left) - _getHeight(node->_right);
}

template <class T>
TreeNode<T>* BinarySearchTree<T>::_rotateRight(TreeNode<T>* y) {
    TreeNode<T>* x = y->_left;
    TreeNode<T>* T2 = x->_right;

    // Perform rotation
    x->_right = y;
    y->_left = T2;

    // Update weights
    y->_weight = 1;
    if (y->_left) y->_weight += y->_left->_weight;
    if (y->_right) y->_weight += y->_right->_weight;

    x->_weight = 1;
    if (x->_left) x->_weight += x->_left->_weight;
    if (x->_right) x->_weight += x->_right->_weight;

    // Update heights
    y->_height = max(_getHeight(y->_left), _getHeight(y->_right)) + 1;
    x->_height = max(_getHeight(x->_left), _getHeight(x->_right)) + 1;

    return x;
}

template <class T>
TreeNode<T>* BinarySearchTree<T>::_rotateLeft(TreeNode<T>* x) {
    TreeNode<T>* y = x->_right;
    TreeNode<T>* T2 = y->_left;

    // Perform rotation
    y->_left = x;
    x->_right = T2;

    // Update weights
    x->_weight = 1;
    if (x->_left) x->_weight += x->_left->_weight;
    if (x->_right) x->_weight += x->_right->_weight;

    y->_weight = 1;
    if (y->_left) y->_weight += y->_left->_weight;
    if (y->_right) y->_weight += y->_right->_weight;

    // Update heights
    x->_height = max(_getHeight(x->_left), _getHeight(x->_right)) + 1;
    y->_height = max(_getHeight(y->_left), _getHeight(y->_right)) + 1;

    return y;
}
