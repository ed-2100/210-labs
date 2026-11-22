// COMSC-210 | Lab 36 | Edwin Burwell

#include <print>

#include "IntBinaryTree.h"

using namespace std;

int main() {
    IntBinaryTree tree;

    array items = {8,2,4,3,9,0,1,5,7,6};

    for (auto i : items) {
        print("Inserting \"{}\"...", i);
        tree.insertNode(to_string(i));
        println(" Done");
    }

    println();

    array removes = {7,1,6};

    for (auto i : removes) {
        print("Removing \"{}\"...", i);
        tree.remove(to_string(i));
        println(" Done");
    }

    println();

    array searches = {-1,4, 1,10};

    for (auto i : searches) {
        println("Searching \"{}\": {}", i, tree.searchNode(to_string(i)) ? "Found" : "Missing");
    }

    println("\nPre Order:");
    tree.displayPreOrder();
    
    println("\nPost Order:");
    tree.displayPostOrder();

    println("\nIn Order");
    tree.displayInOrder();

    return 0;
}
