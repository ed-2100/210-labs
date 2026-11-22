// COMSC-210 | Lab 36 | Edwin Burwell

#include <print>
#include <fstream>
#include <filesystem>
#include <iostream>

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

void add_menu(IntBinaryTree& tree);
void remove_menu(IntBinaryTree& tree);
void search_menu(IntBinaryTree& tree);
void modify_menu(IntBinaryTree& tree);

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
    }

    return 0;
}

bool parse_int(const string& src, int& dst) {
    try {
        dst = stoi(src);
    } catch (invalid_argument) {
        println("\nNot a valid number.");
        return false;
    } catch (out_of_range) {
        println("\nDefinitely out of range.");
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
            println("\nOut of range, try again.");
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
}

void remove_menu(IntBinaryTree& tree) {

}

void search_menu(IntBinaryTree& tree) {

}

void modify_menu(IntBinaryTree& tree) {

}
