#ifndef temp_node
#define temp_node

#include <iostream>
#include <string>
#include <memory>

/*_________________________Node_Class_______________________*/
template <class T>
class Node {

private:
	/*node_variables*/

	T data;
	Node* next = nullptr;

public:
	
	/*constructor*/
	Node(T value, Node* next_ptr = nullptr) : data(value), next(next_ptr) {}

	Node(Node<T>& obj) {
		data = obj.data;
		next = nullptr;
	}

	/*destructor*/
	~Node() {
		delete next;
		//std::cout << "instance of Node class: " << this << ", deleted" << '\n';
	};
	
	/*class methods*/
	void set_data(T new_data) {
		this->data = new_data;
	}

	T get_data() {
		return data;
	};

	void set_next(Node* new_node) {

		this -> next = new_node;
	};

	Node* get_next() {
		return next;

	};

};

#endif




