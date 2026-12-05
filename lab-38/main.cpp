// COMSC-210 | Lab 38 | Edwin Burwell

#include <cassert>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>
#include <print>
#include <fstream>
#include <utility>
#include <vector>

using namespace std;

// The `KeyData` struct.
//
// Holds an entry and its metadata.
struct KeyData {
    string key;

    // Pre-computed hash to reduce
    // CPU cycles on resize.
    size_t hash;
};

// The `HashTable` class.
//
// A custom data structure that's functionally equivalent to a hash set.
class HashTable {
private:
    vector<vector<KeyData>> coarse = {};
    size_t count = 0;

    // Resizes the internal bucketing data structure.
    //
    // ### Arguments
    //
    //  - `n`: The number of buckets to resize to
    void resize(size_t n);

public:
    // Inserts a key.
    //
    // ### Arguments
    //
    //  - `key`: The key to insert
    //
    // ### Returns
    //
    // True on successful insertion.
    bool insert(string key);

    // Checks for the existance of a given key.
    //
    // ### Arguments
    //
    //  - `key`: The key to search for
    //
    // ### Returns
    //
    // True if found.
    bool exists(const string& key) const;

    // Removes a key.
    //
    // ### Arguments
    //
    //  - `key`: The key to remove
    //
    // ### Returns
    //
    // True if successfully removed.
    bool remove(const string& key);

    // Prints the first 100 entries to `stdout`.
    void print_100() const;
};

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

// The `SEARCH` menu
//
// Prompts the user to search for an entry in `table`.
//
// ### Arguments
//
//  - `table`: The table to search in
void search_menu(const HashTable& table);

// The `ADD` menu
//
// Prompts the user to add an entry to `table`.
//
// ### Arguments
//
//  - `table`: The table to add an entry to
void add_menu(HashTable& table);

// The `REMOVE` menu
//
// Prompts the user to remove an entry from `table`.
//
// ### Arguments
//
//  - `table`: The table to remove an entry from
void remove_menu(HashTable& table);

// The `MODIFY` menu
//
// Prompts the user to modify an entry in `table`.
//
//
void modify_menu(HashTable& table);

// The `main` function
//
// Demonstrates a custom hash table implementation.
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
    filesystem::path exe_path(argv[0]);
    filesystem::path exe_dir = exe_path.parent_path();
    filesystem::path input_path = exe_dir / "lab-37-data-3.txt";

    HashTable table;

    print("Reading file...");

    ifstream f(input_path);

    if (!f) {
        println("Failed to open {}", input_path.string());
        return EXIT_FAILURE;
    }

    string buf;
    while (getline(f, buf)) {
        if (!table.insert(buf)) {
            println("Warning: Found duplicate key: {}", buf);
        }
    }

    if (f.bad()) {
        println(
            "An error was encountered while reading from {}",
            input_path.string()
        );
        return EXIT_FAILURE;
    }

    f.close();

    println(" Done\n");

    int choice = 0;

    while (choice != 6) {
        println(
            "===== Hash Tables II =====\n"
            "[1] Display first 100\n"
            "[2] Search\n"
            "[3] Add\n"
            "[4] Remove\n"
            "[5] Modify"
            // "[6] Exit"
        );

        choice = choose_number(1, 6);

        println();

        switch (choice) {
            case 1: println("Printing..."); table.print_100(); break;
            case 2: search_menu(table); break;
            case 3: add_menu(table); break;
            case 4: remove_menu(table); break;
            case 5: modify_menu(table); break;
            case 6: println("Exiting..."); break;
        }

        println();
    }

    return EXIT_SUCCESS;
}

bool HashTable::insert(string key) {
    if (count >= coarse.size()) {
        resize(coarse.size() == 0 ? 1 : coarse.size() * 2);
    }

    size_t key_hash = hash<string>{}(key);
    size_t idx_broad = key_hash % coarse.size();
    vector<KeyData>& fine = coarse[idx_broad];

    auto it_narrow = ranges::find_if(
        fine,
        [&key](KeyData& p){
            return key == p.key;
        }
    );

    if (it_narrow == fine.end()) {
        // Doesn't exist.
        fine.push_back(KeyData {
            .key = move(key),
            .hash = key_hash,
        });

        count += 1;

        return true;
    } else {
        // Already exists.
        return false;
    }
}

bool HashTable::exists(const string& key) const {
    if (coarse.size() == 0) {
        return false;
    }

    size_t key_hash = hash<string>{}(key);
    size_t idx_broad = key_hash % coarse.size();
    const vector<KeyData>& fine = coarse[idx_broad];

    auto it_narrow = ranges::find_if(
        fine,
        [&key](const KeyData& p){
            return key == p.key;
        }
    );

    if (it_narrow == fine.end()) {
        // Doesn't exist.
        return false;
    } else {
        // Exists.
        return true;
    }
}

bool HashTable::remove(const string& key) {
    if (coarse.size() == 0) {
        return false;
    }

    size_t key_hash = hash<string>{}(key);
    size_t idx_broad = key_hash % coarse.size();
    vector<KeyData>& fine = coarse[idx_broad];

    auto it_narrow = ranges::find_if(
        fine,
        [&key](KeyData& p){
            return key == p.key;
        }
    );

    if (it_narrow == fine.end()) {
        // Doesn't exist.
        return false;
    } else {
        // Exists.
        KeyData p = exchange(*it_narrow, move(fine.back()));

        fine.pop_back();

        count -= 1;

        return true;
    }
}

void HashTable::resize(size_t n) {
    vector<vector<KeyData>> coarse_new;
    coarse_new.resize(n);

    for (vector<KeyData>& fine : coarse) {
        for (KeyData& item : fine) {
            size_t idx_broad = item.hash % coarse_new.size();
            coarse_new[idx_broad].push_back(move(item));
        }
    }

    coarse = move(coarse_new);
}

void HashTable::print_100() const {
    if (coarse.size() == 0) {
        return;
    }

    size_t coarse_idx = 0;
    size_t fine_idx = 0;

    for (size_t i = 0; i < 100; i++) {
        while (fine_idx >= coarse[coarse_idx].size()) {
            fine_idx = 0;
            coarse_idx += 1;

            if (coarse_idx >= coarse.size()) {
                return;
            }
        }

        println("{}", coarse[coarse_idx][fine_idx].key);

        fine_idx += 1;
    }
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

void search_menu(const HashTable& table) {
    println("SEARCH");

    print("Key: ");

    string buf;
    getline(cin, buf);

    println();

    if (table.exists(buf)) {
        println("Found.");
    } else {
        println("Not found.");
    }
}

void add_menu(HashTable& table) {
    println("ADD");

    print("Key: ");

    string buf;
    getline(cin, buf);

    println();

    if (table.insert(move(buf))) {
        println("Added.");
    } else {
        println("Already exists.");
    }
}

void remove_menu(HashTable& table) {
    println("REMOVE");

    print("Key: ");

    string buf;
    getline(cin, buf);

    println();

    if (table.remove(buf)) {
        println("Removed.");
    } else {
        println("Not found.");
    }
}

void modify_menu(HashTable& table) {
    println("MODIFY");

    print("Key: ");

    string key_old;
    getline(cin, key_old);

    if (!table.exists(key_old)) {
        println("\nNot found.");
        return;
    }

    print("Replace with: ");

    string key_new;
    getline(cin, key_new);

    if (key_new == key_old) {
        println("\nNo change.");
        return;
    }

    if (table.exists(key_new)) {
        println("\nAlready exists.");
        return;
    }

    table.remove(key_old);
    table.insert(key_new);

    println("\nDone.");
}
