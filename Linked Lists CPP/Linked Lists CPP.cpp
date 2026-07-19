// Linked Lists CPP.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
//#include "linked_list.hpp"
//#include "link_list_node.hpp"
#include "link_list.hpp"

#include <memory>
int main()
{
    {
        // testing the node class for the basis of a linked list 
        Node<std::string>* node1 = new Node<std::string>("hi");

        Node<std::string>* node2 = new Node<std::string>("there");

        Node<std::string>* node3 = new Node<std::string>("Obi Wan Kenobi");

        node1->set_next(node2);

        node2->set_next(node3);

        std::cout << node1->get_data() << '\n';

        std::cout << node1->get_next()->get_data() << '\n';

        std::cout << node1->get_next()->get_next()->get_data() << "\n\n";

        node3->set_data("Luke Skywalker");

        std::cout << node1->get_data() << '\n';

        std::cout << node1->get_next()->get_data() << '\n';

        std::cout << node1->get_next()->get_next()->get_data() << '\n';

        delete node1;

        std::cout << "\n\n\n";
    }
    
    
    {
        // building and sorting a linked list of integers

        std::vector<int> vector = { 9,3,2,4,1,6,7,8,5,11,234,556,12,10,9,14,-5,-2 };

        std::unique_ptr<Linked_List<int>> list = std::make_unique<Linked_List<int>>();

        list->builder(vector);

        std::cout << "length of linked list: " << list->length() << "\n";

        std::cout << "unsorted: ";
        
        list->print();

        list->sort();

        std::cout << "sorted: ";

        list->print();

        std::cout << "\n\n\n";
    }
   
    {
        // building and sorting a linked lidt of chars

        std::vector<char> vector = { 'i','j','c','f','d','a','g','e','h','l','k','b', 'o', 'z','w','s','n','x','p','v','q','y','u','r','t','m'};

        std::unique_ptr<Linked_List<char>> list = std::make_unique<Linked_List<char>>();

        list->builder(vector);

        std::cout << "length of linked list: " << list->length() << "\n";

        std::cout << "unsorted: ";

        list->print();

        list->sort();

        std::cout << "sorted: ";

        list->print();

        std::cout << "\n\n\n";
    }

    {
        // building and sorting a linked list of strings

        std::vector<std::string> vector = { "John","Tamsin","Lily","Silas","Lynda","Trevor","Sue","Harrison","Harper","Harvey","Alfie","Lucas","Felicity", "Nancy", "Dylan", "Rusty","Eddie", "Bella"};

        std::unique_ptr<Linked_List<std::string>> list = std::make_unique<Linked_List<std::string>>();

        list->builder(vector);

        std::cout << "length of linked list: " << list->length() << "\n";

        std::cout << "unsorted: ";

        list->print();

        list->sort();

        std::cout << "sorted: ";

        list->print();

        // testing the length function counts to the end of the linked list from any given starting point
        std::cout << "\nlength of linked list starting from the fourth node: " << list->length(list->get_head()->get_next()->get_next()->get_next()) << '\n';

        std::cout << "\n\n\n";



        //std::unique_ptr<Linked_List<std::string>> list2 = std::make_unique<Linked_List<std::string>>(*list);
        std::unique_ptr<Linked_List<std::string>> list2 = std::make_unique<Linked_List<std::string>>();

        list2->builder(vector);
       
        Linked_List<std::string> list3 = *list2 + *list;
        std::unique_ptr<Linked_List<std::string>> list4 = std::make_unique<Linked_List<std::string>>(list3);
        
        list4->print();
        std::cout << "\n\n\n";
        list4->remove_by_index(3);

        list4->add_by_index(3,  "JOHNO");

        list4->print();
        std::cout << "\n\n\n";
        Node<std::string> new_node = Node<std::string>("JOHHHHHNNNNNN");

        Linked_List<std::string> list5 = *list2 + new_node;
        std::unique_ptr<Linked_List<std::string>> list6 = std::make_unique<Linked_List<std::string>>(list5);

        list6->print();
        std::cout << "\n\n\n";

        Linked_List<std::string> list7 = new_node + *list2;
        std::unique_ptr<Linked_List<std::string>> list8 = std::make_unique<Linked_List<std::string>>(list7);

        list8->print();
        std::cout << "\n\n\n";

        list8->reverse();

        list8->print();
    }
   

    
    
    
    return 0;

}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
