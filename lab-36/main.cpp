// COMSC-210 | Lab 36 | Edwin Burwell

#include <print>

#include "IntBinaryTree.h"

using namespace std;

int main() {
    IntBinaryTree tree;

    array items = {8,2,4,3,9,0,1,5,7,6};

    for (auto i : items) {
        print("Inserting {}...", i);
        tree.insertNode(i);
        println(" Done");
    }

    array searches = {-1,4,10};

    for (auto i : searches) {
        println("Searching {}: {}", i, tree.searchNode(i) ? "Found" : "Missing");
    }

    tree.displayInOrder();
    tree.

    return 0;
}
