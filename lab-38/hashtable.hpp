// COMSC-210 | Lab 38 | Edwin Burwell

#pragma once

#include <string>
#include <vector>
#include <cstddef>

// The `KeyData` struct.
//
// Holds an entry and its metadata.
struct KeyData {
    std::string key;

    // Pre-computed hash to reduce
    // CPU cycles on resize.
    size_t hash;
};

// The `HashTable` class.
//
// A custom data structure that's functionally equivalent to a hash set.
class HashTable {
private:
    std::vector<std::vector<KeyData>> coarse = {};
    size_t count = 0;

    // Resizes the internal bucketing data structure.
    //
    // ### Arguments
    //
    //  - `n`: The number of buckets to resize to
    void resize(size_t n);

public:
    // Inserts `key`.
    //
    // ### Arguments
    //
    //  - `key`: The key to insert
    //
    // ### Returns
    //
    // True on successful insertion.
    bool insert(std::string key);

    // Checks for the existance of `key`.
    //
    // ### Arguments
    //
    //  - `key`: The key to search for
    //
    // ### Returns
    //
    // True if found.
    bool exists(const std::string& key) const;

    // Removes `key`.
    //
    // ### Arguments
    //
    //  - `key`: The key to remove
    //
    // ### Returns
    //
    // True if successfully removed.
    bool remove(const std::string& key);

    // Prints the first 100 entries to `stdout`.
    void print_100() const;
};
