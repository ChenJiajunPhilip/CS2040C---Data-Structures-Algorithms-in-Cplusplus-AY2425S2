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
	treenode<t>*  _insert(treenode<t>* current, t x);
	void _inorderprint(treenode<t>*);
	void _postorderprint(treenode<t>*);
	void _preorderprint(treenode<t>*);
	treenode<t>* _rightrotation(treenode<t>*);
	treenode<t>* _leftrotation(treenode<t>*);
	treenode<t>* _searchmax(treenode<t>*);
	treenode<t>* _searchmin(treenode<t>*);
	treenode<t>* _search(treenode<t>*, t);
	void _destroysubtree(treenode<t>*);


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

	int rank(const t& x);
	t select(int rank);

};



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


	if (current->_item > x)
	{
		if (current->_left)
			current->_left = _insert(current->_left, x);
		else
		{
			current->_left = new treenode<t>(x);
			_size++;
		}
	}
	else if (x > current->_item) {
		if (current->_right)
			current->_right = _insert(current->_right, x);
		else
		{
			current->_right = new treenode<t>(x);
			_size++;
		}
	}
	else
		return current; // when the node already existed in the tree

	return current;

}

template <class t>
treenode<t>* binarysearchtree<t>::_searchmax(treenode<t>* current) {
	return current;
}


template <class t>
treenode<t>* binarysearchtree<t>::_searchmin(treenode<t>* current) {
	return current;
}

template <class t>
treenode<t>* binarysearchtree<t>::_search(treenode<t>* current, t x) {
	return null;
}


template <class t>
t binarysearchtree<t>::successor(t x)
{
	return t();
}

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
int  binarysearchtree<t>::rank(const t& x)
{
	return -1;
}

template <class t>
t  binarysearchtree<t>::select(int rank)
{
	return t();
}
