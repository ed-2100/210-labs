#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string_view>
#include <print>

using namespace std;

uint64_t sum_ascii(string_view input);

int main() {
    char a = 'A';
    cout << a << endl;
    cout << (int) a << endl;
    int b = 66;
    cout << b << endl;
    cout << (char) b << endl;

    cout << sum_ascii("AA") << endl;

    return 0;
}

//
//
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
