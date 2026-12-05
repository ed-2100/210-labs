// COMSC-210 | Lab 38 | Edwin Burwell

#include <cassert>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <print>
#include <fstream>
#include <utility>
#include <vector>

using namespace std;

struct KeyData {
    string key;

    // Pre-computed hash to reduce
    // CPU cycles on resize.
    size_t hash;
};

struct HashTable {
    vector<vector<KeyData>> coarse = {};
    size_t count = 0;

    bool insert(string key);
    bool exists(string key);
    bool remove(string key);
    void resize(size_t n);
};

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

    vector<string> strings;

    print("Reading file...");

    ifstream f(input_path);

    if (!f) {
        println("Failed to open {}", input_path.string());
        return EXIT_FAILURE;
    }

    string buf;
    while (getline(f, buf)) {
        strings.push_back(move(buf));
    }

    if (f.bad()) {
        println(
            "An error was encountered while reading from {}",
            input_path.string()
        );
        return EXIT_FAILURE;
    }

    f.close();

    println(" Done");

    return EXIT_SUCCESS; // :)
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

bool HashTable::exists(string key) {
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
        return true;
    }
}

bool HashTable::remove(string key) {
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

    for (auto&& fine : coarse) {
        for (auto&& item : fine) {
            size_t idx_broad = item.hash % coarse_new.size();
            coarse_new[idx_broad].push_back(move(item));
        }
    }

    coarse = move(coarse_new);
}
