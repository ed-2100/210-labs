// COMSC-210 | Lab 37 | Edwin Burwell

#include <cassert>
#include <cstdint>
#include <filesystem>
#include <list>
#include <map>
#include <ranges>
#include <string>
#include <string_view>
#include <print>
#include <fstream>
#include <vector>

using namespace std;

int64_t gen_hash_index(string_view input);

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

    int64_t sum = 0;

    for (const auto& s : strings) {
        sum += gen_hash_index(s);
    }

    println("The sum is {}, which is {}.", sum, sum == 69893419 ? "correct" : "incorrect");

    map<int, list<string>> hash_table;

    print("Inserting items into hash table...");

    for (const auto& s : strings) {
        auto hash = gen_hash_index(s);

        auto it = hash_table.find(hash);

        if (it == hash_table.end()) {
            hash_table.insert_or_assign(hash, list{s});
        } else {
            auto it_l = ranges::find(it->second, s);

            if (it_l == it->second.end()) {
                it->second.push_back(s);
            } else {
                *it_l = s;
            }
        }
    }

    println(" Done.");

    println("Printing first 100 entries...");

    for (const auto& [a, b] : hash_table | ranges::views::take(100)) {
        println("Key: {} Value: {}", a, b);
    }

    return 0;
}

int64_t gen_hash_index(string_view input) {
    int64_t sum = 0;

    for (const char& c : input) {
        sum += static_cast<int>(c);
    }

    return sum;
}
