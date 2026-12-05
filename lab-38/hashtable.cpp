// COMSC-210 | Lab 38 | Edwin Burwell

#include "hashtable.hpp"

#include <print>
#include <utility>

using namespace std;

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
