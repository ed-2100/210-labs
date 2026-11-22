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
        tree.insertNode(buf);
    }
    println("Done");

    println("\nDisplaying In Order...");
    tree.displayInOrder();

    return 0;
}
