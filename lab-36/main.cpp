// COMSC-210 | Lab 36 | Edwin Burwell

#include <print>
#include <fstream>
#include <filesystem>
#include <iostream>
#include <charconv>
#include <cstdlib>

#include "IntBinaryTree.h"

using namespace std;

// Helper for parsing integers.
//
// Prints an error mesage when invalid input is given.
//
// ### Arguments
//
//  - `src`: String to parse
//  - `dst`: Destination to store the parsed integer
//
// ### Returns
//
// True when parsing was successful.
bool parse_int(const string& src, int& dst);

// Prompts the user to pick a number in `[min, max]`.
//
// ### Arguments
//
//  - `min`: The minimum allowed number
//  - `max`: The maximum allowed number
//
// ### Returns
//
// The chosen number.
int choose_number(int min, int max);

// Prompts the user to add an item to the tree.
//
// ### Arguments
//
//  - `tree`: The tree to operate on.
void add_menu(IntBinaryTree& tree);

// Prompts the user to remove an item from the tree.
//
// ### Arguments
//
//  - `tree`: The tree to operate on.
void remove_menu(IntBinaryTree& tree);

// Prompts the user to search for an item in the tree.
//
// ### Arguments
//
//  - `tree`: The tree to operate on.
void search_menu(IntBinaryTree& tree);

// Prompts the user to modify an item in the tree.
//
// ### Arguments
//
//  - `tree`: The tree to operate on.
void modify_menu(IntBinaryTree& tree);

// The `main` function
//
// Demonstrates a custom implementation of a binary tree.
//
// ### Arguments
//
// - `argc`: The length of `argv`.
// - `argv`: The arguments passed to the program.
//
// ### Returns
//
// A signed integer value, where `0` means success.
int main(int argc, const char** argv) {
    IntBinaryTree tree;

    filesystem::path exe_path(argv[0]);
    filesystem::path exe_dir = exe_path.parent_path();
    filesystem::path codes_path = exe_dir / "codes.txt";

    print("Loading codes and building tree...");

    ifstream f(codes_path);

    if (!f) {
        println("Failed to open {}", codes_path.string());
        return EXIT_FAILURE;
    }

    string buf;
    while (getline(f, buf)) {
        tree.insertNode(move(buf));
    }

    if (f.bad()) {
        println(
            "An error was encountered while reading from {}",
            codes_path.string()
        );
        return EXIT_FAILURE;
    }

    f.close();

    println(" Done\n");

    int choice = 0;

    while (choice != 5) {
        println(
            "===== Records BST =====\n"
            "[1] Add\n"
            "[2] Remove\n"
            "[3] Search\n"
            "[4] Modify\n"
            "[5] Exit"
        );

        choice = choose_number(1, 5);

        println();

        switch (choice) {
            case 1: add_menu(tree); break;
            case 2: remove_menu(tree); break;
            case 3: search_menu(tree); break;
            case 4: modify_menu(tree); break;
            case 5: println("Exiting..."); break;
        }

        println();
    }

    return EXIT_SUCCESS; // :)
}

bool parse_int(const string& src, int& dst) {
    const char* first = src.data();
    const char* last = first + src.size();
    auto [ptr, err] = from_chars(first, last, dst);

    if (err == errc::invalid_argument || ptr != last) {
        println("Not a valid number.");
        return false;
    }

    if (err == errc::result_out_of_range) {
        println("Definitely out of range.");
        return false;
    }

    return true;
}

int choose_number(int min, int max) {
    int choice;

    while (true) {
        print("Choice --> ");

        string buf;
        getline(cin, buf);

        if (!parse_int(buf, choice)) continue;
        
        if (choice < min || choice > max) {
            println("Out of range.");
            continue;
        }

        break;
    }

    return choice;
}

void add_menu(IntBinaryTree& tree) {
    println("ADD");

    print("Value: ");

    string buf;
    getline(cin, buf);

    if (tree.searchNode(buf)) {
        println("\nAlready exists.");
        return;
    }
    
    tree.insertNode(buf);

    println("\nAdded.");
}

void remove_menu(IntBinaryTree& tree) {
    println("REMOVE");

    print("Value: ");

    string buf;
    getline(cin, buf);

    if (!tree.searchNode(buf)) {
        println("\nDoes not exist.");
        return;
    }
    
    tree.remove(buf);

    println("\nRemoved.");
}

void search_menu(IntBinaryTree& tree) {
    println("SEARCH");

    print("Value: ");

    string buf;
    getline(cin, buf);

    println();

    if (tree.searchNode(buf)) {
        println("Found.");
    } else {
        println("Not found.");
    }
}

void modify_menu(IntBinaryTree& tree) {
    println("MODIFY");

    print("Value: ");

    string remove;
    getline(cin, remove);

    if (!tree.searchNode(remove)) {
        println("\nDoes not exist.");
        return;
    }
    
    string add;
    print("Replace with: ");

    getline(cin, add);

    if (tree.searchNode(add)) {
        println("\nAlready exists.");
        return;
    }
    
    tree.remove(remove);
    tree.insertNode(add);

    println("\nSuccess.");
}
