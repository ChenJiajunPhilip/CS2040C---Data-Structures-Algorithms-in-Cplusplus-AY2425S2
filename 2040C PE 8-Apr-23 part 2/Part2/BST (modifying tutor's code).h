#pragma once
#include <iostream>
using namespace std;

template <class t>
class binarysearchtree;

template <class t>
class treenode {
private:
    t _item;
    treenode<t>* _left;
    treenode<t>* _right;
    int _height;
    int _weight; // new addition
public:
    treenode(t x) { _left = _right = null; _item = x; _height = 0; _weight = 1; };

    friend binarysearchtree<t>;
};

template <class t>
class binarysearchtree {
protected:
    int _size;
    treenode<t>* _root;
    void _printtree(int indent, treenode<t>*, bool withheightandweight);

    // the following functions are optional for you to implement. 
    treenode<t>* _insert(treenode<t>* current, t x);
    void _inorderprint(treenode<t>*);
    void _postorderprint(treenode<t>*);
    void _preorderprint(treenode<t>*);
    treenode<t>* _rightrotation(treenode<t>*);
    treenode<t>* _leftrotation(treenode<t>*);
    treenode<t>* _searchmax(treenode<t>*);
    treenode<t>* _searchmin(treenode<t>*);
    treenode<t>* _search(treenode<t>*, t);
    void _destroysubtree(treenode<t>*);

    // helper functions for avl balancing
    int _getheight(treenode<t>* node);
    int _getbalancefactor(treenode<t>* node);
    treenode<t>* _rotateright(treenode<t>* y);
    treenode<t>* _rotateleft(treenode<t>* x);

public:
    binarysearchtree() { _root = null; _size = 0; }
    ~binarysearchtree();
    int size() { return _size; };
    void insert(t);
    void printtree(bool withheightandweight = 1);
    void inorderprint();
    void postorderprint();
    void preorderprint();
    t searchmax() { return t(); };
    t searchmin() { return t(); };
    bool exist(t x) { return t(); };
    t search(t x) { return t(); };
    t successor(t);
    void _updateheightandweight(treenode<t>*);
    //treenode<t>* _successor(t);
    void deletenode(t x);
    treenode<t>* _deletenode(treenode<t>* current, t x);

    int rank(const t& x);
    t select(int rank);

};


template <class t>
void binarysearchtree<t>::_updateheightandweight(treenode<t>* node) {
    // update height
    node->_height = max(_getheight(node->_left), _getheight(node->_right)) + 1;

    // update weight
    node->_weight = 1; // start with the current node
    if (node->_left) node->_weight += node->_left->_weight;
    if (node->_right) node->_weight += node->_right->_weight;
}


template <class t>
void binarysearchtree<t>::insert(t x)
{
    _root = _root ? _insert(_root, x) : new treenode<t>(x);
    if (_size == 0) _size++;
}

template <class t>
void binarysearchtree<t>::_printtree(int indent, treenode<t>* node, bool withheightandweight) {

    if (!node)
        return;

    if (node->_right)
        _printtree(indent + 2, node->_right, withheightandweight);
    for (int i = 0; i < indent; i++)
        cout << "  ";
    cout << node->_item;
    if (withheightandweight)
        cout << "(h=" << node->_height << ",w=" << node->_weight << ")";
    cout << endl;
    if (node->_left)
        _printtree(indent + 2, node->_left, withheightandweight);


};

template <class t>
void binarysearchtree<t>::printtree(bool withheightandweight) {
    _printtree(0, _root, withheightandweight);
}


template <class t>
void binarysearchtree<t>::preorderprint() {

    _preorderprint(_root);
    cout << endl;
}


template <class t>
void binarysearchtree<t>::_preorderprint(treenode<t>* node) {
    if (!node) return;
    cout << node->_item << " ";
    _preorderprint(node->_left);
    _preorderprint(node->_right);
}


template <class t>
void binarysearchtree<t> ::_destroysubtree(treenode<t>* node)
{
    if (node->_left)
        _destroysubtree(node->_left);
    if (node->_right)
        _destroysubtree(node->_right);
    delete node;
}

template <class t>
binarysearchtree<t> :: ~binarysearchtree()
{
    if (_root)
        _destroysubtree(_root);
}



template <class t>
void binarysearchtree<t>::inorderprint() {
}


template <class t>
void binarysearchtree<t>::_inorderprint(treenode<t>* node) {
}


template <class t>
void binarysearchtree<t>::postorderprint() {
}


template <class t>
void binarysearchtree<t>::_postorderprint(treenode<t>* node) {
}

template <class t>
treenode<t>* binarysearchtree<t>::_insert(treenode<t>* current, t x) {
    // normal bst insertion
    if (current == null) {
        _size++;
        return new treenode<t>(x);
    }

    if (x < current->_item)
        current->_left = _insert(current->_left, x);
    else if (x > current->_item)
        current->_right = _insert(current->_right, x);
    else
        return current; // duplicate items not allowed

    // update height and weight
    /*current->_height = max(_getheight(current->_left), _getheight(current->_right)) + 1;

    current->_weight = 1;
    if (current->_left) current->_weight += current->_left->_weight;
    if (current->_right) current->_weight += current->_right->_weight;*/
    _updateheightandweight(current);

    // get balance factor to check if this node became unbalanced
    int balance = _getbalancefactor(current);

    // left left case
    if (balance > 1 && x < current->_left->_item)
        return _rotateright(current);

    // right right case
    if (balance < -1 && x > current->_right->_item)
        return _rotateleft(current);

    // left right case
    if (balance > 1 && x > current->_left->_item) {
        current->_left = _rotateleft(current->_left);
        return _rotateright(current);
    }

    // right left case
    if (balance < -1 && x < current->_right->_item) {
        current->_right = _rotateright(current->_right);
        return _rotateleft(current);
    }

    return current;
}

template <class t>
treenode<t>* binarysearchtree<t>::_searchmax(treenode<t>* current) {
    return current;
}


template <class t>
treenode<t>* binarysearchtree<t>::_searchmin(treenode<t>* current) {
    if (!current) return nullptr;

    while (current->_left)
        current = current->_left;

    return current;
}

template <class t>
treenode<t>* binarysearchtree<t>::_search(treenode<t>* current, t x) {
    return null;
}


template <class t>
t binarysearchtree<t>::successor(t x) {
    if (!_root) return t();

    treenode<t>* current = _root;
    treenode<t>* successor = nullptr;

    while (current) {
        if (x < current->_item) {
            successor = current;
            current = current->_left;
        }
        else if (x > current->_item) {
            current = current->_right;
        }
        else {
            // if right subtree exists, successor is the minimum in right subtree
            if (current->_right) {
                successor = _searchmin(current->_right);
            }
            break;
        }
    }
    //(successor != nullptr) ? return successor->_item : return t();
    return successor ? successor->_item : t();
    
}

//template <class t>
//t binarysearchtree<t>::successor(t x) {
//    treenode<t>* successornode = _successor(x);
//    if (!successornode)
//        return t(); // return default value if no successor found
//
//    return successornode->_item;
//}
template <class t>
treenode<t>* binarysearchtree<t>::_leftrotation(treenode<t>* node)
{
    return node;
}

template <class t>
treenode<t>* binarysearchtree<t>::_rightrotation(treenode<t>* node)
{
    return node;
}

template <class t>
int binarysearchtree<t>::rank(const t& x)
{
    int rankcount = 0;
    treenode<t>* current = _root;

    while (current != null) {
        if (current->_item > x) {
            // move to left subtree
            current = current->_left;
        }
        else if (current->_item < x) {
            // add weight of left subtree + 1 for current node
            rankcount += (current->_left ? current->_left->_weight : 0) + 1;
            // move to right subtree
            current = current->_right;
        }
        else {
            // found the item, add left subtree weight + 1 for current
            return rankcount + (current->_left ? current->_left->_weight : 0) + 1;
        }
    }

    // item not found
    return -1;
}

template <class t>
t binarysearchtree<t>::select(int rank)
{
    if (rank < 1 || rank > _size)
        return t(); // invalid rank

    treenode<t>* current = _root;

    while (current != null) {
        int leftsize = current->_left ? current->_left->_weight : 0;
        int currentrank = leftsize + 1;

        if (rank == currentrank) {
            // found the element with the requested rank
            return current->_item;
        }
        else if (rank < currentrank) {
            // the element with requested rank is in the left subtree
            current = current->_left;
        }
        else {
            // the element is in the right subtree; adjust rank
            rank -= currentrank;
            current = current->_right;
        }
    }

    return t(); // should not reach here if rank is valid
}

// helper functions for avl balancing
template <class t>
int binarysearchtree<t>::_getheight(treenode<t>* node) {
    if (node == null) return -1;
    return node->_height;
}

template <class t>
int binarysearchtree<t>::_getbalancefactor(treenode<t>* node) {
    if (node == null) return 0;
    return _getheight(node->_left) - _getheight(node->_right);
}

template <class t>
treenode<t>* binarysearchtree<t>::_rotateright(treenode<t>* y) {
    treenode<t>* x = y->_left;
    treenode<t>* t2 = x->_right;

    // perform rotation
    x->_right = y;
    y->_left = t2;

    _updateheightandweight(y);
    _updateheightandweight(x);
    return x;
}


template <class t>
treenode<t>* binarysearchtree<t>::_rotateleft(treenode<t>* x) {
    treenode<t>* y = x->_right;
    treenode<t>* t2 = y->_left;

    // perform rotation
    y->_left = x;
    x->_right = t2;

    _updateheightandweight(y);
    _updateheightandweight(x);
    return x;
}



template <class t>
void binarysearchtree<t>::deletenode(t x) {
    _root = _deletenode(_root, x);
}

template <class t>
treenode<t>* binarysearchtree<t>::_deletenode(treenode<t>* current, t x) {
    if (!current) return nullptr;

    // recursively find the node to delete
    if (x < current->_item) {
        current->_left = _deletenode(current->_left, x);
    }
    else if (x > current->_item) {
        current->_right = _deletenode(current->_right, x);
    }
    else {
        // found the node to delete
        if (!current->_left && !current->_right) {
            // case 1: leaf node
            delete current;
            return nullptr;
        }
        else if (!current->_left) {
            // case 2: only right child
            treenode<t>* temp = current->_right;
            delete current;
            return temp;
        }
        else if (!current->_right) {
            // case 2: only left child
            treenode<t>* temp = current->_left;
            delete current;
            return temp;
        }
        else {
            // case 3: two children
            treenode<t>* minnode = _searchmin(current->_right);
            current->_item = minnode->_item; // replace with the minimum value from the right subtree
            current->_right = _deletenode(current->_right, minnode->_item); // delete the minimum value from the right subtree
        }
    }

    // update height and weight
    _updateheightandweight(current);

    // check balance and perform rotations if necessary
    int balance = _getbalancefactor(current);

    // left left case
    if (balance > 1 && _getbalancefactor(current->_left) >= 0)
        return _rotateright(current);

    // right right case
    if (balance < -1 && _getbalancefactor(current->_right) <= 0)
        return _rotateleft(current);

    // left right case
    if (balance > 1 && _getbalancefactor(current->_left) < 0) {
        current->_left = _rotateleft(current->_left);
        return _rotateright(current);
    }

    // right left case
    if (balance < -1 && _getbalancefactor(current->_right) > 0) {
        current->_right = _rotateright(current->_right);
        return _rotateleft(current);
    }

    return current;
}



