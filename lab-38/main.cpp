// COMSC-210 | Lab 38 | Edwin Burwell

#include <cassert>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <print>
#include <fstream>
#include <vector>

using namespace std;

struct PersonalInfo {
    string name;
    string age;
    string favorite_color;
    vector<string> inventory;
};

struct KVPair {
    string key;

    // Pre-computed hash to reduce
    // CPU cycles on resize.
    size_t hash;
};

struct HashMap {
    vector<vector<KVPair>> coarse = {};
    size_t count = 0;
};

bool hashmap_put(HashMap& map, string key);
bool hashmap_get(HashMap& map, string key);
bool hashmap_remove(HashMap& map, string key);
void hashmap_resize(HashMap& map, size_t n);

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

bool hashmap_put(HashMap& map, string key) {
    if (map.count >= map.coarse.size()) {
        size_t n = map.coarse.size() == 0 ? 1 : map.coarse.size();
        hashmap_resize(map, n);
    }

    size_t key_hash = hash<string>{}(key);

    size_t idx_broad = key_hash % map.coarse.size();

    vector<KVPair>& fine = map.coarse[idx_broad];

    auto it_narrow = find_if(
        fine.begin(),
        fine.end(),
        [&key](KVPair& p){
            return key == p.key;
        }
    );

    if (it_narrow == fine.end()) { // Doesn't exist.
        fine.push_back(KVPair {
            .key = move(key),
            .hash = key_hash,
        });

        map.count += 1;

        return true;
    } else { // Already exists.
        return false;
    }
}

bool hashmap_get(HashMap& map, string key) {
    size_t key_hash = hash<string>{}(key);

    size_t idx_broad = key_hash % map.coarse.size();

    vector<KVPair>& fine = map.coarse[idx_broad];

    auto it_narrow = find_if(
        fine.begin(),
        fine.end(),
        [&key](KVPair& p){
            return key == p.key;
        }
    );

    if (it_narrow == fine.end()) { // Doesn't exist.
        return false;
    } else { // Exists.
        return true;
    }
}

bool hashmap_remove(HashMap& map, string key) {
    size_t key_hash = hash<string>{}(key);

    size_t idx_broad = key_hash % map.coarse.size();

    vector<KVPair>& fine = map.coarse[idx_broad];

    auto it_narrow = find_if(
        fine.begin(),
        fine.end(),
        [&key](KVPair& p){
            return key == p.key;
        }
    );

    if (it_narrow == fine.end()) { // Doesn't exist.
        return false;
    } else { // Exists.
        KVPair p = exchange(*it_narrow.base(), move(fine.back()));
        
        // I wish this function would just return
        // the value of the thing it popped.
        fine.pop_back();

        map.count -= 1;
        
        return true;
    }
}

void hashmap_resize(HashMap& map, size_t n) {
    vector<vector<KVPair>> coarse_new;
    coarse_new.resize(n);

    for (auto&& fine : map.coarse) {
        for (auto&& item : fine) {
            size_t idx_broad = item.hash % coarse_new.size();
            coarse_new[idx_broad].push_back(move(item));
        }
    }

    map.coarse = move(coarse_new);
}
