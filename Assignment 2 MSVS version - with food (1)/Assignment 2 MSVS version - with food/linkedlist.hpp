#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <initializer_list>
#include <string>
#include <stdexcept>
#include <sstream>

template <typename T> struct Node {
    T element;
    Node<T>* next;

    Node(T element) : element{ element }, next{ nullptr } {}
    Node(T element, Node<T>* next) : element{ element }, next{ next } {}
};

template <typename T> class List {
private:
    size_t m_size;
    Node<T>* m_head;

    // Feel free to add helper functions here, if necessary

public:
    // Constructs an empty container
    List() : m_size{ 0 }, m_head{ nullptr } {}

    // Constructs the container with the contents of the initializer list
    List(std::initializer_list<T> init_list) : m_size{ 0 }, m_head{ nullptr } {
        auto it = init_list.end();
        while (--it != init_list.begin()) {
            push_head(*it);
        }
        push_head(*it);
    }

    // Rule of three:
    // If a class requires a user-defined destructor, a user-defined copy
    // constructor, or a user-defined copy assignment operator, it almost
    // certainly requires all three.

    // Destructor
    //Delete every node in Linked list
    ~List() {
        // TODO: (Optional) Implement this method
        Node<T>* curr = m_head;
        while (curr != nullptr) {
            Node<T>* temp = curr;
            curr = curr->next;
            std::cout << "Deleting node with element: ";
            std::cout << temp->element;
            std::cout << std::endl;
            delete temp;
            
        }
        m_size = 0;
    }

    // Copy constructor
    List(const List<T>& other) {
        // TODO: (Optional) Implement this method
    }

    // Copy assignment
    List<T>& operator=(const List<T>& other) {
        // TODO: (Optional) Implement this method
    }

    // Returns the contents of the head node
    const T& head() {
        if (m_size <= 0) {
            throw std::out_of_range("List is empty");
        }
        return m_head->element;
    }

    // Checks whether the container is empty
    bool empty() const { return m_size == 0; }

    // Returns the number of elements
    size_t size() const { return m_size; }

    // Inserts an element to the head
    void push_head(const T& element) {
        Node<T>* node = new Node<T>{ element, m_head };
        m_head = node;
        m_size++;
    }

    // Removes the head element
    void pop_head() {
        if (m_size <= 0) {
            throw std::out_of_range("List is empty");
        }
        Node<T>* node = m_head;
        m_head = m_head->next;
        delete node;
        m_size--;
    }

    // Checks whether the container contains the specified element
    bool contains(const T& element) const {
        // TODO: Implement this method
        Node<T>* current = m_head;
        while (current != nullptr) {
            if (current->element == element) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    // Extracts the maximum element from the container
    T extract_max() {
        if (m_size <= 0) {
            throw std::out_of_range("List is empty");
        }

        // TODO: Implement this method
        Node<T>* curr_max = m_head;
        Node<T>* prev_max = nullptr;
        Node<T>* current = m_head;
        Node<T>* previous = nullptr;
        while (current != nullptr) {
            if (curr_max->element < current->element) {
                curr_max = current;
                prev_max = previous;
            }
            previous = current;
            current = current->next;
        }

        // curr pointer store in temp pointer
        T temp = curr_max->element;
        if (prev_max == nullptr) {
            m_head = m_head->next;
        }
        else {
            // prev pointer point to next pointer
            prev_max->next = curr_max->next;
        }
        // delete curr pointer
        delete curr_max;
        m_size--;
        return temp;

        //throw std::logic_error("extract_max not yet implemented");
    }

    // Reverse the container
    void reverse() {
        // TODO: Implement this method
        Node<T>* curr = m_head;
        Node<T>* prev = nullptr;
        Node<T>* temp = nullptr;
        while (curr != nullptr) {
            temp = curr->next;
            curr->next = prev;
            prev = curr;
            curr = temp;
        }
        m_head = prev;
    }

    // General template for to_string1
    template <typename U>
    std::string to_string1(U& x) const {
        return std::to_string(x);
    }

    // Specialization for std::string
    std::string to_string1(std::string& x) const {
        return "\"" + x + "\"";
    }

    // Returns a std::string equivalent of the container
    std::string to_string() const {
        // TODO: Implement this method
        Node<T>* ptr = m_head;
        if (empty())
            return "{}";
        std::string s = "{";
        for (int i = 0;i < m_size - 1;i++) {
            // put your ptr->_item into a string
            s += to_string1(ptr->element);
            s += ", ";
            ptr = ptr->next;
        }
        s += to_string1(ptr->element);
        s += "}";
        return s;
    }
};

#endif