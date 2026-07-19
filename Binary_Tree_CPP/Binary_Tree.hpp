#ifndef BINARY_TREE
#define BINARY_TREE

//-------------------------------------------Library Imports-----------------------------------------------------------
#include <iostream>
#include <vector>		//vector
#include <memory>		
#include <deque>		//deque
#include <algorithm>	//sort

#include "Vector_Tools.hpp" //structs->vec_halfing_data, funcs->vec_halfing, vec_half



//---------------------------------------------Node struct-------------------------------------------------------------
/// <summary>
/// A Node that can be used to build a binary tree.
/// </summary>
/// <typeparam name="T"></typeparam>
template <typename T>
struct Node {
	
	/// <summary>
	///The data conatined at the node.
	/// </summary>
	T data{};
	
	/// <summary>
	///A pointer to the next node on the right side of the current node.
	/// </summary>
	Node<T>* right;
	
	/// <summary>
	///A pointer to the next node on the left side of the current pointer.
	/// </summary>
	Node<T>* left;

	/// <summary>
	/// A creation operator for the Node struct.
	/// </summary>
	/// <param name="right"></param>
	/// <param name="left"></param>
	Node(Node<T>* right = nullptr, Node<T>* left = nullptr) : right{ right }, left{ left } {}

	/// <summary>
	/// A destruction operator for the node struct.
	/// </summary>
	~Node() {
		delete right;
		delete left;
		std::cout << "node deleted" << '\n';
	}
};


//------------------------------------------Binary Tree class----------------------------------------------------------
/// <summary>
/// A Binary tree class. Allows for construction of various types of binary tree utilisng the class methods breadth_build,
/// binary_search_build from a given vector after object intialisation. Binary_Tree objects can be searched with the
/// breadth first search function and printed to console with breadth_first_serach_print method.
/// </summary>
/// <typeparam name="T"></typeparam>
template <typename T>
class Binary_Tree {
private:

	/// <summary>
	///Pointer to the root of the binary tree.
	/// </summary>
	Node<T>* head;

public:


	//----------------------------------Constructors and Destructors------------------------------------------------------
	//--------------------------------------------------------------------------------------------------------------------
	
	/// <summary>
	///Constructors of a binary tree object.
	/// </summary>
	Binary_Tree(Node<T>* head = nullptr) : head{ head } {}
	
	/// <summary>
	///Destructor of a binary tree object.
	/// </summary>
	~Binary_Tree() {
		delete head;
		std::cout << "Binary Tree deleted" << '\n';
	}


	//--------------------------------------Getters and setters-----------------------------------------------------------
	//--------------------------------------------------------------------------------------------------------------------
	
	/// <summary>
	///Get head of binary tree.
	/// </summary>
	Node<T>* get_head() {
		return head;
	}
	
	
	//--------------------------------------Class methods-----------------------------------------------------------------
	//--------------------------------------------------------------------------------------------------------------------
	
	/// <summary>
	/// Building a binary tree from a vector recursivly. Utilises the vec_half function.
	/// </summary>
	/// <param name="vec"></param>
	/// <returns> nullptr if vector length is 0, the current tree node if the vector size is greater than 0.</returns>
	Node<T>* build_tree_breadth(std::vector<T>& vec) {
		if (vec.size() == 0) {
			
			return nullptr;
		}
	
		Node<T>* new_head = new Node<T>();

		new_head->data = vec[0];

		std::pair<std::vector<T>, std::vector<T>> half = vec_half(vec);

		new_head -> left = build_tree_breadth(half.first);

		new_head -> right = build_tree_breadth(half.second);
		
		return new_head;
		
	}


	/// <summary>
	/// Calls the build_tree_breadth function to create a binary tree and assigns teh head of the binary tree object to
	/// the root of the created tree.
	/// </summary>
	/// <param name="vec"></param>
	void breadth_build(std::vector<T>& vec) {
		delete this->head;
		this -> head = build_tree_breadth(vec);
	}
	
	
	/// <summary>
	/// builds a binary search tree recursivly by node Utilises the struct vec_halfing_data and the function vec_halfing.
	/// </summary>
	/// <param name="vec"></param>
	/// <returns>nullptr if vec size zero, current node when tree node is constructed<./returns>
	Node<T>* build_tree_search(std::vector<T>& vec) {
		if (vec.size() == 0) {
			
			return nullptr;
		}
		
		std::vector<T> sorted = vec;

		std::sort(sorted.begin(), sorted.end());
		
		vec_halfing_data<T> halfed = vec_halfing(sorted);

		Node<T>* current = new Node<T>();

		current -> data = halfed.data;

		current -> left = build_tree_search(halfed.lower);

		current -> right = build_tree_search(halfed.higher);

		return current;
	}


	/// <summary>
	/// Call the build search tree function and creates a pointer to the root node as the head of the binary search tree. 
	/// </summary>
	/// <param name="vec"></param>
	void binary_search_build(std::vector<T>& vec) {
		delete this->head;
		this->head = build_tree_search(vec);
	}


	/// <summary>
	/// Perfoms a breadth first search on the bninary tree.
	/// </summary>
	/// <returns> vector of vectors containing each level in the binary tree</returns>
	std::vector<std::vector<T>> breadth_first_search() {
		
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


	/// <summary>
	/// calls teh function breadth_first_search and prints out teh resulst to console.
	/// </summary>
	void breadth_first_search_print() {
		
		std::vector<std::vector<T>> results = this->breadth_first_search();

		for (std::vector<int> vec : results) {
		
			for (int element : vec) {
			
				std::cout << element << ' ';
			}
			
			std::cout << '\n';
		}
	}

	/// <summary>
	/// Inverts a single node switching the left right pointers.
	/// </summary>
	/// <param name="node"></param>
	/// <returns></returns>
	Node<T>* invert_nodes(Node<T>* node) {
		if (node == nullptr) {
			return nullptr;
		}
		Node<T>* left = node->left;
		Node<T>* right = node->right;
		node->left = right;
		node->right = left;
		invert_nodes(node->left);
		invert_nodes(node->right);
		return node;
	}

	/// <summary>
	/// Inverts a binary tree by calling the invert nodes function.
	/// </summary>
	void invert() {
		this->head = invert_nodes(this->head);
	}

	/// <summary>
	/// Recursive pre depth first search.
	/// </summary>
	/// <param name="node"></param>
	/// <param name="vec"></param>
	void pre_depth_node_recursion(Node<T>* node, std::vector<T>& vec) {
		if (node != nullptr) {
			pre_depth_node_recursion(node->left, vec);
			vec.push_back(node->data);
			pre_depth_node_recursion(node->right, vec);
		}
	}

	/// <summary>
	/// Calls the pre_depth_node_recursion function for the object and returns the result as a vector.
	/// </summary>
	/// <returns> A vector of the pre depth search results.</returns>
	std::vector<T> pre_depth_search() {
		std::vector<T> result;
		pre_depth_node_recursion(this->head, result);
		return result;
	}

	/// <summary>
	/// Prints out the pre depth search. Calls the pre_depth_search function.
	/// </summary>
	void pre_depth_search_print() {
		std::vector<T> result = pre_depth_search();
			for (T element : result) {
				std::cout << element << ", ";
		}
		std::cout << "\n\n";
	}

	/// <summary>
	/// Recursive in order depth first search.
	/// </summary>
	/// <param name="node"></param>
	/// <param name="vec"></param>
	void inorder_depth_node_recursion(Node<T>* node, std::vector<T>& vec) {
		if (node != nullptr) {
			vec.push_back(node->data);
			inorder_depth_node_recursion(node->left, vec);
			inorder_depth_node_recursion(node->right, vec);
		}
	}

	/// <summary>
	/// Calls the inorder_depth_node_recursion function for the object and returns the result as a vector.
	/// </summary>
	/// <returns>A vector of the in order depth first search results.</returns>
	std::vector<T> inorder_depth_search() {
		std::vector<T> result;
		inorder_depth_node_recursion(this->head, result);
		return result;
	}

	/// <summary>
	/// Prints out the in order depth search. Calls the pre_depth_search function.
	/// </summary>
	void inorder_depth_search_print() {
		std::vector<T> result = inorder_depth_search();
		for (T element : result) {
			std::cout << element << ", ";
		}
		std::cout << "\n\n";
	}

	/// <summary>
	/// Recursive post depth first search.
	/// </summary>
	/// <param name="node"></param>
	/// <param name="vec"></param>
	void post_depth_node_recursion(Node<T>* node, std::vector<T>& vec) {
		if (node != nullptr) {
			post_depth_node_recursion(node->left, vec);
			post_depth_node_recursion(node->right, vec);
			vec.push_back(node->data);
		}
	}

	/// <summary>
	/// Calls the post_depth_node_recursion function for the object and returns the result as a vector.
	/// </summary>
	/// <returns>A vector of the post depth first search results.</returns>
	std::vector<T> post_depth_search() {
		std::vector<T> result;
		post_depth_node_recursion(this->head, result);
		return result;
	}

	/// <summary>
	/// Prints out the post depth search. Calls the pre_depth_search function.
	/// </summary>
	void post_depth_search_print() {
		std::vector<T> result = post_depth_search();
		for (T element : result) {
			std::cout << element << ", ";
		}
		std::cout << "\n\n";
	}

	
//--------------------------------------end of binary tree class-------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
};



#endif