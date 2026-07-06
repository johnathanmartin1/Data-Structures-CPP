#ifndef BINART_TREE
#define BINARY_TREE

#include <iostream>
#include <vector>
#include <memory>
#include <deque>

template <typename T>
std::pair<std::vector<T>, std::vector<T>> vec_half(std::vector<T>& vec) {
	
	std::pair<std::vector<T>, std::vector<T>> halfs;
	
	size_t vec_size = vec.size();
	
	if ((vec_size - 1) % 2 == 1) {
	
		vec_size = vec_size + 1;
	}
	
	size_t vec_size_half = (vec_size - 1) / 2;
	
	std::vector<T> first_half(vec.begin() + 1, vec.begin() + 1 + vec_size_half);
	
	std::vector<T> second_half(vec.begin() + 1 + vec_size_half, vec.end());
	
	halfs.first = first_half;
	
	halfs.second =second_half;
	
	return halfs;
}


template <typename T>
struct Node {
	T data{};
	Node<T>* right;
	Node<T>* left;

	Node(Node<T>* right = nullptr, Node<T>* left = nullptr) : right{ right }, left{ left } {}

	~Node() {
		delete right;
		delete left;
		std::cout << "node deleted" << '\n';
	}
};



template <typename T>
class Binary_Tree {
private:
	Node<T>* head;

public:
	Binary_Tree(Node<T>* head = nullptr) : head{ head } {}

	~Binary_Tree() {
		delete head;
		std::cout << "Binary Tree deleted" << '\n';
	}

	Node<T>* get_head() {
		return head;
	}

	Node<T>* build_tree_breadth(std::vector<T>& vec) {
		if (vec.size() == 0) {
			
			return nullptr;
		}
	
		Node<T>* new_head = new Node<T>();

		new_head->data = vec[0];

		std::pair<std::vector<T>, std::vector<T>> half = vec_half(vec);

		new_head->left = build_tree_breadth(half.first);

		new_head->right = build_tree_breadth(half.second);
		
		return new_head;
		
	}

	void breadth_build(std::vector<T>& vec) {
		
		this->head = build_tree_breadth(vec);
	}

	std::vector<std::vector<T>> binary_search() {
		
		std::vector<std::vector<T>> data_by_breadth;
		
		std::deque<Node<T>*> queue = { this->head };
		
		while (queue.size()!=0) {
		
			std::vector<T> current_level;
			
			size_t len_q = queue.size();
			
			for (size_t i = 0; i < len_q; ++i) {
			
				Node<T>* current = queue.front();
				
				queue.pop_front();
				
				if (current) {
				
					current_level.push_back(current->data);
					
					queue.push_back(current->left);
					
					queue.push_back(current->right);
				}

			}
			
			data_by_breadth.push_back(current_level);
		}
		
		return data_by_breadth;
	}

	void binary_search_print() {
		
		std::vector<std::vector<T>> results = this->binary_search();

		for (std::vector<int> vec : results) {
		
			for (int element : vec) {
			
				std::cout << element << ' ';
			}
			
			std::cout << '\n';
		}
	}


	






};








#endif