#include "Binary_Tree.hpp"

int main() {
	// testing the vector halfing function
	std::vector<int> vec = { 1,2,3,4,5,6,7 };
	//std::pair<std::vector<int>, std::vector<int>> half = vec_half(vec);

	//for (int element : half.second) {
	//	std::cout << element << '\n';
	//}
	//
	Binary_Tree<int> tree = Binary_Tree<int>();
	tree.breadth_build(vec);

	//std::cout << tree.get_head()->data << '\n';
	//std::cout << tree.get_head()->left->data << '\n';
	//std::cout << tree.get_head()->right->data << '\n';

	//std::vector<std::vector<int>> binary_search_data = tree.binary_search();

	//tree.breadth_first_search_print();

	//Binary_Tree<int> tree1 = Binary_Tree<int>();
	//tree.binary_search_build(vec);

	//tree.breadth_first_search_print();

	//tree.invert();

	tree.breadth_first_search_print();

	tree.pre_depth_search_print();

	tree.inorder_depth_search_print();

	tree.post_depth_search_print();
	return 0;
}