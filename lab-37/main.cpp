// COMSC-210 | Lab 37 | Edwin Burwell

#include <cassert>
#include <cstdint>
#include <filesystem>
#include <string_view>
#include <print>
#in

using namespace std;

int64_t sum_ascii(string_view input);

int main(int argc, const char** argv) {
    filesystem::path exe_path(argv[0]);
    filesystem::path exe_dir = exe_path.parent_path();
    filesystem::path input_path = exe_dir / "lab-37-data-3.txt";

    println("Reading file...");

    ifstream f(input_path);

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

    auto input = "536B9DFC93AF";

    println("Summing {}...", input);
    auto sum = sum_ascii(input);

    println("The sum is {}, which is {}.", sum, sum == 729 ? "correct" : "incorrect");

    return 0;
}

int64_t sum_ascii(string_view input) {
    auto sum = 0;

    for (const char& c : input) {
        sum += c;
    }

    return sum;
}

/*
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/
