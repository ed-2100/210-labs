// COMSC-210 | Lab 36 | Edwin Burwell

#include <print>
#include <fstream>
#include <filesystem>

#include "IntBinaryTree.h"

using namespace std;

int main(int argc, const char** argv) {
    IntBinaryTree tree;

    filesystem::path exe_path(argv[0]);
    filesystem::path exe_dir = exe_path.parent_path();
    filesystem::path codes_path = exe_dir / "codes.txt";

    ifstream file(codes_path);

    println("Loading codes and building tree...");

    string buf;
    while (getline(file, buf)) {
        tree.insertNode(buf);
    }
    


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
