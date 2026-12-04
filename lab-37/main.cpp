// COMSC-210 | Lab 37 | Edwin Burwell

#include <cassert>
#include <cstdint>
#include <string_view>
#include <print>

using namespace std;

int64_t sum_ascii(string_view input);

int main() {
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
