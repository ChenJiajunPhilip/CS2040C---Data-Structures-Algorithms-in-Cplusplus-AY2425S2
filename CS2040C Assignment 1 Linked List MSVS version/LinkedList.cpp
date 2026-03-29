#include "LinkedList.h"
#include <stdexcept>


// copy the following code to coursemology without the above line of "#include "LinkedList.h""
// Returns the value at head
int List::head() {
	// TODO: Implement this method
	if (empty())
		throw std::out_of_range("List is empty");
	return m_head->element;
}
// Checks whether the container is empty
bool List::empty() const {
	// TODO: Implement this method
	return (m_size == 0);
}
// Returns the number of elements
size_t List::size() const {
	// TODO: Implement this method
	return m_size;
}
// Inserts an element to the head
void List::push_head(int element) {
	// TODO: Implement this method
	Node* aNewNode = new Node(element);
	aNewNode->next = m_head;
	m_head = aNewNode;
	m_size++;
}
// Removes the head element
int List::pop_head() {
	int result;
	// TODO: Implement this method
	if (empty())
		throw std::out_of_range("List is empty");
	if (m_size > 0) {
		Node* temp = m_head;
		result = m_head->element;
		m_head = m_head->next;

		delete temp;
		m_size--;
	}
	return result;
}
// Checks whether the container contains the specified element
bool List::contains(int element) const {
	// TODO: Implement this method
	//use while loop 
	Node* temp = m_head;
	while (temp) {
		if (temp->element == element) {
			return true;
		}
		temp = temp->next;
	}
	return false;
}
// Returns a std::string equivalent of the container
std::string List::to_string() const {
	Node* ptr = m_head;
	if (empty())
		return "{}";
	std::string s = "{";
	for (int i = 0;i < m_size - 1;i++) {
		// put your ptr->_item into a string
		s += std::to_string(ptr->element);
		s += ", ";
		ptr = ptr->next;
	}
	s += std::to_string(ptr->element);
	s += "}";
	return s;
}