// COMSC-210 | Labs 40 through 42 | Edwin Burwell

#include "ticketstore.hpp"

#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <random>
#include <string>
#include <iostream>
#include <print>
#include <array>

using namespace std;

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
int choose_number(int min, int max, string_view prompt = "Choice --> ");

// Prompts the user to open a ticket.
//
// ### Arguments
//
//  - `db`: The `TicketStore` to operate on.
void menu_create(TicketStore& db);

// Prompts the user to remove a ticket.
//
// ### Arguments
//
//  - `db`: The `TicketStore` to operate on.
void menu_remove(TicketStore& db);

// Prompts the user to edit the status of a ticket.
//
// ### Arguments
//
//  - `db`: The `TicketStore` to operate on.
void menu_status(TicketStore& db);

// Prompts the user to edit the description of a ticket.
//
// ### Arguments
//
//  - `db`: The `TicketStore` to operate on.
void menu_description(TicketStore& db);

// Prompts the user to edit the subject of a ticket.
//
// ### Arguments
//
//  - `db`: The `TicketStore` to operate on.
void menu_subject(TicketStore& db);

// Prompts the user to edit the priority of a ticket.
//
// ### Arguments
//
//  - `db`: The `TicketStore` to operate on.
void menu_priority(TicketStore& db);

// Takes a ticket off the opened queue in order
// of opening and displays it to the user.
//
// ### Arguments
//
//  - `db`: The `TicketStore` to operate on.
void menu_queue(TicketStore& db);

// Takes a ticket off the priority queue and
// gives its ID to the user.
//
// ### Arguments
//
//  - `db`: The `TicketStore` to operate on.
void menu_pqueue(TicketStore& db);

// Prompts the user for an ID and displays its associated ticket.
//
// ### Arguments
//
//  - `db`: The `TicketStore` to operate on.
void menu_display_single(TicketStore& db);

// Prompts the user to choose a priority.
//
// ### Returns
//
// The priority chosen.
Priority choose_priority();

// Prompts the user to choose a status.
//
// ### Returns
//
// The chosen status
Status choose_status();

// The `main` function
//
// Implements a custom help desk ticket manager.
//
// ### Arguments
//
// - `argc`: The length of `argv`.
// - `argv`: The arguments passed to the program.
//
// ### Returns
//
// A signed integer value, where `0` means success.
int main() {
    TicketStore db;

    array subjects = {
        "Broken Computer",
        "No Wifi",
        "Potential Virus",
        "Projector Not Working",
        "Failing HDMI Cable",
        "Unable To Login",
        "Phishing Scam",
        "Unknown Error",
        "Website Blocked",
        "Computer Won't Boot",
        "Canvas Issue",
        "Need Admin Priviledges",
        "Permission Denied",
        "Missing Files",
        "Broken Screen",
        "Laptop Won't Charge",
        "Internet Not Accessible",
        "Computer Keeps Crashing",
        "Program Failed Successfully",
        "Security Vulnerability"
    };

    array descriptions = {
        "Seems to stem from...",
        "So I don't know what's going on, but...",
        "For the past few days, their...",
        "I can't seem to get it to...",
        "Need to put in a work order...",
        "Client reports that they've been...",
        "Unsure if this is legit yet...",
        "Need to triage...",
        "Requires further approval...",
        "Will take in for repairs...",
    };

    mt19937 gen(43);
    uniform_int_distribution<size_t> dist_priority(0, 4);
    uniform_int_distribution<size_t> dist_subjects(0, subjects.size() - 1);
    uniform_int_distribution<size_t> dist_descriptions(0, descriptions.size() - 1);
    uniform_int_distribution<size_t> dist_status(0, 1);

    for (size_t i = 0; i < 20; i++) {
        db.create(TicketCreateInfo {
            static_cast<Priority>(dist_priority(gen)),
            subjects[dist_subjects(gen)],
            descriptions[dist_descriptions(gen)],
            static_cast<Status>(dist_status(gen))
        });
    }

    int choice = 0;

    while (choice != 11) {
        println(
            "===== Help Desk Ticket System =====\n"
            "[1]  Display All\n"
            "[2]  Create\n"
            "[3]  Delete\n"
            "[4]  Edit Status\n"
            "[5]  Edit Description\n"
            "[6]  Edit Subject\n"
            "[7]  Edit Priority\n"
            "[8]  Get Newly-Opened Ticket in Order of Priority\n"
            "[9]  Get Newly-Opened Ticket in Order of Opening\n"
            "[10] Display Ticket\n"
            "[11] Exit"
        );

        choice = choose_number(1, 11);

        println();

        switch (choice) {
            case 1: println("Printing..."); db.display_all(); break;
            case 2: menu_create(db); break;
            case 3: menu_remove(db); break;
            case 4: menu_status(db); break;
            case 5: menu_description(db); break;
            case 6: menu_subject(db); break;
            case 7: menu_priority(db); break;
            case 8: menu_pqueue(db); break;
            case 9: menu_queue(db); break;
            case 10: menu_display_single(db); break;
            case 11: println("Exiting..."); break;
        }

        println();
    }


    return EXIT_SUCCESS; // :)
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

int choose_number(int min, int max, string_view prompt) {
    int choice;

    while (true) {
        cout << prompt;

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

void menu_create(TicketStore& db) {
    println("CREATE TICKET");

    print("Subject: ");

    string subject;
    getline(cin, subject);

    print("Description: ");

    string description;
    getline(cin, description);

    Priority priority = choose_priority();

    Status status = choose_status();

    uint64_t id = db.create(TicketCreateInfo {
        .priority = priority,
        .subject = subject,
        .description = description,
        .status = status
    });

    println("\nCreated. ID: {}", id);
}

void menu_remove(TicketStore& db) {
    println("DELETE TICKET");

    int choice = choose_number(1, INT_MAX, "ID: ");

    if (db.remove(choice)) {
        println("\nDeleted.");
    } else {
        println("\nNot found.");
    }
}

void menu_status(TicketStore& db) {
    println("EDIT STATUS");

    int id = choose_number(1, INT_MAX, "ID: ");

    Status buf;
    if (!db.get_status(id, buf)) {
        println("\nNot Found.");
    }

    println("Current status: {}", status_to_string(buf));

    println("New status:");

    Status new_status = choose_status();

    db.set_status(id, new_status);

    println("\nChanged status to: {}", status_to_string(new_status));
}

void menu_description(TicketStore& db) {
    println("EDIT DESCRIPTION");

    int id = choose_number(1, INT_MAX, "ID: ");

    string_view buf;
    if (!db.get_description(id, buf)) {
        println("\nNot found.");
        return;
    }

    println("Current description: {}", buf);

    print("New description: ");

    string description;
    getline(cin, description);

    db.set_description(id, description);

    println("\nChanged description to: {}", description);
}

void menu_priority(TicketStore& db) {
    println("EDIT PRIORITY");

    int id = choose_number(1, INT_MAX, "ID: ");

    Priority buf;
    if (!db.get_priority(id, buf)) {
        println("\nNot found.");
        return;
    }

    println("Current priority: {}", priority_to_string(buf));

    print("New priority: ");

    Priority priority = choose_priority();

    db.set_priority(id, priority);

    println("\nChanged priority to: {}", priority_to_string(priority));
}

void menu_subject(TicketStore& db) {
    println("EDIT SUBJECT");

    int id = choose_number(1, INT_MAX, "ID: ");

    string_view buf;
    if (!db.get_subject(id, buf)) {
        println("\nNot found.");
        return;
    }

    println("Current subject: {}", buf);

    print("New subject: ");

    string subject;
    getline(cin, subject);

    db.set_subject(id, subject);

    println("\nChanged subject to: {}", subject);
}

void menu_queue(TicketStore& db) {
    println("TAKE REGULAR");

    uint64_t id;
    if (!db.pop_queue(id)) {
        println("\nNo pending newly-opened tickets.");
        return;
    }

    println("\nFound ticket: {}", id);
}

void menu_pqueue(TicketStore& db) {
    println("TAKE PRIORITY");

    uint64_t id;
    if (!db.pop_pqueue(id)) {
        println("\nNo pending newly-opened tickets.");
        return;
    }

    println("\nFound ticket: {}", id);
}

void menu_display_single(TicketStore& db) {
    println("DISPLAY TICKET");

    int id = choose_number(1, INT_MAX, "ID: ");

    if (!db.exists(id)) {
        println("\nNot found.");
        return;
    }

    println();

    db.display_ticket(id);

    println("\nDone.");

}

Priority choose_priority() {
    println(
        "Priorities:\n"
        "[1] Very Low\n"
        "[2] Low\n"
        "[3] Medium\n"
        "[4] High\n"
        "[5] Critical"
    );

    int choice = choose_number(1, 5);

    return static_cast<Priority>(choice - 1);
}

Status choose_status() {
    println(
        "Statuses:\n"
        "[1] Closed\n"
        "[2] Open"
    );

    int choice = choose_number(1, 2);

    return static_cast<Status>(choice - 1);
}
