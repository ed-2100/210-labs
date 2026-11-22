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

    print("Loading codes and building tree...");
    string buf;
    while (getline(file, buf)) {
        tree.insertNode(move(buf));
    }
    println(" Done");

    println("\nDisplaying In Order...");
    tree.displayInOrder();

    int choice = 0;

    while (choice != 4) {
        println("===== Records BST =====\n\n"
                "Main Menu:\n"
                " 1. Add Entry\n"
                " 2. Remove Entry\n"
                " 3. Search for Entry\n");
    }

    return 0;
}
