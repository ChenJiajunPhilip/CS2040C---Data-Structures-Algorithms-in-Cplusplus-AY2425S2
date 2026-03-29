

#include <iostream>
using namespace std;

#define SPLITSTR "Splitting: "
#define INTOSTR "Into :"
#define MERGESTR "Merging: "


class ListNode {

private:
    int _item;
    ListNode* _next;

public:
    ListNode( int );        // Constructs the list node with parameter
    void printItem();       // Prints the item

    friend class List;
};

class List { //head

private:
    ListNode* _head;
    int _size;

public:
    List();                             // Constructs an empty list
    ~List();                            // Destructs a list

    void insertHead( int );             // Inserts the new value into the linked list
    int getHeadItem();                  // Retrieves the value in the head node
    int removeHead();                   // Removes the head node and returns the value removed

    void bubbleSort();            // TODO: Implement bubble sort
    void mergeSort();                   // Calls the recursive merge sort function

    void split( List* );                // TODO: Splits the linked lists into two halves
    void merge( List* );                // TODO: Merge two linked lists in ascending order

    void print();                 // Prints all items of the linked lists.
};







/*
 * LISTNODE CONSTRUCTUORS AND FUNCTIONS
 */
ListNode::ListNode(int item) {
    _item = item;
    _next = NULL;
}

void ListNode::printItem() {
    cout << _item;
}


/*
 * LIST CONSTRUCTORS AND FUNCTIONS
 */
List::List() {
    _head = NULL;
    _size = 0;
}

List::~List() {
    while (_head) {
        removeHead();
    }
}

void List::insertHead(int item) {
    ListNode* newNode = new ListNode(item);
    newNode->_next = _head;
    _head = newNode;
    _size++;
}

int List::getHeadItem() {
    return _head->_item;
}

int List::removeHead() {
    int item = -32768;  //this no. was chosen as its less likely to be in the LL.
    ListNode* temp;

    if (_head) {
        temp = _head;
        item = getHeadItem();
        _head = _head->_next;
        delete temp;
        _size--;
    }

    return item;
}

//List invertedList = {90,80,70,60,50,40,30,20,10,0}
void List::bubbleSort() {
    
    
    // TODO: Implement bubble sort on this implementation of single linked list.
    //       Print the linked list after every pass in the outer iteration
    //       using print(false) function in List class if parameter is true.
    //       The list should be sorted in ascending order.

    // ENTER YOUR ANSWER BELOW.
    //1st while loop: get 90 to the top
    int i = 0;
    while (i < _size-1) {
        ListNode* current = _head;
        while ((current != nullptr) && (current->_next != nullptr)) {
            if (current->_item > current->_next->_item) {
                int temp = current->_item;
                current->_item = current->_next->_item;
                current->_next->_item = temp; 
            }
            current = current->_next;
        }
        print();
        i += 1;
    }
    // ENTER YOUR ANSWER ABOVE.
}

void List::mergeSort() {
    /*
    // modify this function
    // 
    // each time you split a list
    cout << SPLITSTR;
    // original unsplitted list print
    print();
    cout << INTOSTR << endl;
    // original splitted list print (but it's halved)
    // the other splitted list print


    // after you sorted the two lists
    cout << MERGESTR << endl;
    // original splitted list print (but it's halved)
    // the other splitted list print
    
    // after you merged the above two sorted lists
    cout << INTOSTR;
    // print the merged sorted single list
    print();
    */
    
    if (_head == NULL || _head->_next == NULL) {
        return;
    }

    // Create new list for second half
    List secondHalf;

    // Split the list
    cout << SPLITSTR;
    print();
    cout << INTOSTR << endl;
    split(&secondHalf);
    print();
    secondHalf.print();

    // Recursively sort both halves
    mergeSort();
    secondHalf.mergeSort();

    // Merge the sorted halves
    cout << MERGESTR << endl;
    print();
    secondHalf.print();
    merge(&secondHalf);
    cout << INTOSTR;
    print();
    
}


void List::split(List* otherlist) {
    // TODO: Implement splitting of the current list.
    //       The first half of the list will be pointed by itself.
    //       The second half of the list will be pointed by otherList.
    //       It is guaranteed that the original list will have more than one node.
    //
    //       No need to print within split()
    
    // ENTER YOUR ANSWER BELOW.
    if (_head == nullptr || _head->_next == nullptr) return;
    int firsthalfsize = _size / 2;
    ListNode* current = _head;
    for (int i = 1; i < firsthalfsize; i++) {
        current = current->_next;
    }
    otherlist->_head = current->_next;
    current->_next = nullptr;
    otherlist->_size = _size - firsthalfsize;
    _size = firsthalfsize;
   // ENTER YOUR ANSWER ABOVE.
}

void List::merge(List* otherlist) {
    // TODO: Implement merging of current list and otherList.
    //       The otherList should be empty after merging.
    //       It is guaranteed that both lists are non-empty.
    //
    //       No need to print within merge()
    // ENTER YOUR ANSWER BELOW.
    ListNode* result = nullptr;
    ListNode** lastptrref = &result;
    ListNode* a = _head;
    ListNode* b = otherlist->_head;
    while (a && b) {
        if (a->_item <= b->_item) {
            *lastptrref = a;
            a = a->_next;
        }
        else {
            *lastptrref = b;
            b = b->_next;
        }
        lastptrref = &((*lastptrref)->_next);
    }
    if (a) *lastptrref = a;
    if (b) *lastptrref = b;
    _head = result;
    _size += otherlist->_size;
    otherlist->_head = nullptr;
    otherlist->_size = 0;
}


void List::print() {

    ListNode* curr = _head;

    while (curr) {
        cout << curr->_item;
        cout << " ";
        curr = curr->_next;
    }

    cout << endl;
}




