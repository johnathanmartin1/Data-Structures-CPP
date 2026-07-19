#ifndef linked_list
#define linked_list

#include <vector>

#include "link_list_node.hpp"

template <class T>
class Linked_List{

private:
	Node<T>* head;

public:
	//constructors anbd desctructor------------------------------//
	Linked_List(Node<T>* intial_head=nullptr): head(intial_head) {
	}


	Linked_List( Linked_List<T>& obj) {
		
		Node<T>* new_head = new Node<T>(obj.head->get_data());
		
		head = new_head;
		
		Node<T>* current_new = head;
		
		Node<T>* current = obj.get_head();
		
		while (current->get_next() != nullptr) {
			current = current->get_next();
			
			Node<T>* new_node = new Node<T>(current->get_data());
			
			current_new->set_next(new_node);
			
			current_new = new_node;
			
		}
	}


	~Linked_List() {
		delete head;
	}

	//getter for head of list------------------------------------//
	Node<T>* get_head() {
		return head;
	}

	//class methods----------------------------------------------//
	void builder(std::vector<T>& vec) {

		this -> head = new Node<T>(vec[0]);
		
		Node<T>* current = head;
		
		for (auto i = vec.begin() + 1; i != vec.end(); i++) {

			Node<T>* new_node = new Node<T>(*i);

			current->set_next(new_node);

			current = new_node;
		}
	}


	int length(Node<T>* node = nullptr) {
		if (node == nullptr) {
			node = head;
		}
		int count{};
		Node<T>* current = node;
		bool not_end_of_list = true;
		while (not_end_of_list) {
			count++;
			if (current->get_next() == nullptr) {
				not_end_of_list = false;
			}
			else {
			current = current->get_next();
			}
		}
		return count;
	}


	std::vector<T> to_vector() {
		int vec_length = length(head);
		
		int insertion_pos{};
		
		std::vector<T> vec(vec_length);
		
		Node<T>* current = head;
		
		bool not_end_of_list = true;
		
		while (not_end_of_list) {
			vec[insertion_pos] = current->get_data();
			
			if (current->get_next() == nullptr) {
				
				not_end_of_list = false;
			}
			else {
				
				current = current->get_next();
				
				insertion_pos++;
			}
			
		}
		return vec;
	}


	void print() {
		
		std::vector<T> vec = to_vector();
		
		for (T data : vec) {
		
			std::cout << data << ' ';
		}
		
		std::cout << '\n';
	}


	void sort() {
		
		int len = length(head);

		Node<T>* current = head;
		
		int correct_order_count{};

		while (correct_order_count != len) {
			
			if (current->get_next() == nullptr) { // resest the linked list to the head once it reaches the end
				
				current = head;
				
			}
			
			Node<T>* next = current->get_next();
			
			if (next->get_data() < current->get_data()) { // swaps the next data in the linked list for the current data if the next data is smaller

				T temp_data = current->get_data();

				current->set_data(next->get_data());

				next->set_data(temp_data);

				current = next;

				correct_order_count = 0; 
			}
			else {

				current = next;

				correct_order_count++;
			}
			
		}

	}


	void remove_by_index(int index) {
		Node<T>* current = this->head;
		
		Node<T>* previous = nullptr;
		
		for (int i = 0; i < index; ++i) {
		
			previous = current;
			
			current = current->get_next();
		}
		
		previous->set_next(current->get_next());
	}
	

	void add_by_index(int index, T data) {
		Node<T>* current = this->head;

		Node<T>* previous = nullptr;

		for (int i = 0; i < index; ++i) {
			
			previous = current;

			current = current->get_next();
		}

		Node<T>* new_node = new Node<T>(data);

		new_node->set_next(current);

		previous->set_next(new_node);
	}
	
	void reverse_recursion(Node<T>* current) {
		Node<T>* next = current->get_next();
		if (next->get_next() != nullptr) {
		reverse_recursion(next);
		}
		else {
			this->head->set_next(nullptr);
			this->head = next;
		}
		next->set_next(current);
	}

	void reverse() {
		reverse_recursion(this->head);
		//this->head->set_next(nullptr);
	}

	


};

template <typename T>
Linked_List<T> operator+(Linked_List<T>& list0, Linked_List<T>& list1) {
	Linked_List<T> new_list0(list0);

	Node<T>* current = new_list0.get_head();
	
	while (current->get_next() != nullptr) {
	
		current = current->get_next();
	}
	
	Node<T>* add_head = list1.get_head();
	
	while (add_head->get_next() != nullptr) {
	
		Node<T>* new_data = new Node<T>(add_head->get_data());
		
		current->set_next(new_data);
		
		add_head = add_head->get_next();
		
		current = current->get_next();
	}
	
	Node<T>* new_data = new Node<T>(add_head->get_data());
	
	current->set_next(new_data);
	
	return new_list0;

}


template <typename T>
Linked_List<T> operator+(Linked_List<T>& list0,  Node<T>& node) {
	Linked_List<T> new_list0(list0);

	Node<T>* current = new_list0.get_head();

	while (current->get_next() != nullptr) {

		current = current->get_next();
	}

	Node<T>* add_node = new Node<T>(node.get_data());

	current->set_next(add_node);

	return new_list0;

}


template <typename T>
Linked_List<T> operator+( Node<T>& node,  Linked_List<T>& list0) {
	
	Node<T>* new_node = new Node<T>(node.get_data());
	
	Linked_List<T> new_node_head = Linked_List<T>(new_node);

	Node<T>* new_list = new_node_head.get_head();

	Node<T>* current = list0.get_head();

	while (current->get_next() != nullptr) {
		
		Node<T>* add_node = new Node<T>(current->get_data());

		new_list->set_next(add_node);

		new_list = new_list->get_next();

		current = current->get_next();
	}

	Node<T>* add_node = new Node<T>(current->get_data());

	new_list->set_next(add_node);

	return new_node_head;

}



#endif
