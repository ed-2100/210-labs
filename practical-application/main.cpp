#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <vector>
#include <iostream>
#include <print>

using namespace std;

using Time = chrono::system_clock::time_point;

enum class Priority {
    VeryLow,
    Low,
    Medium,
    High,
    Critical
};

enum class Status {
    Closed,
    Open
};

struct Ticket {
    uint64_t id;
    Priority priority;
    string subject;
    string description;
    Status status;
    Time created;
    Time modified;
    uint64_t generation;
};

struct TicketCreateInfo {
    Priority priority;
    string subject;
    string description;
};

struct TicketStore {
    vector<Ticket> tickets;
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

int main(int argc, const char** argv) {

    // Features
    // Create Ticket
    // Modify Ticket
    // Delete Ticket
    // Get Highest-Priority Open Ticket
    // Get Ticket in Order of Opening
    
    return EXIT_SUCCESS;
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
