// COMSC-210 | Labs 39 and 40 | Edwin Burwell

#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <queue>
#include <random>
#include <string>
#include <unordered_map>
#include <vector>
#include <iostream>
#include <print>
#include <array>

using namespace std;

// The `Priority` enum.
//
// Represents the priority of a `Ticket`.
enum class Priority {
    VeryLow,
    Low,
    Medium,
    High,
    Critical
};

// The `Status` enum.
//
// Represents the status of a `Ticket`.
enum class Status {
    Closed,
    Open
};

string_view status_to_string(const Status& status);
string_view priority_to_string(const Priority& priority);

// The `Ticket` struct.
//
// Holds all info on a given ticket.
struct Ticket {
    uint64_t id;
    Priority priority;
    string subject;
    string description;
    Status status;
    uint64_t generation;

    // Prints the `Ticket` to `stdout`.
    void print() const;
};

// The `TicketCreateInfo` struct.
//
// Acts as a proxy for creating `Ticket`s in the `TicketStore`.
struct TicketCreateInfo {
    Priority priority;
    string subject;
    string description;
    Status status;
};

struct QueueEvent {
    uint64_t id;
    uint64_t generation;
};

// The `TicketStore` class.
//
// Stores and manages `Tickets`.
class TicketStore {
private:
    vector<Ticket> tickets;
    uint64_t id_counter = 1;

    unordered_map<uint64_t, size_t> id_map;
    queue<QueueEvent> open_queue;

public:
    // Creates a new `Ticket`
    //
    // ### Arguments
    //
    // - `create_info`: The metadata to create the ticket with
    //
    // ### Returns
    //
    // The ticket ID
    uint64_t create(TicketCreateInfo create_info);

    bool remove(uint64_t id);
    bool set_status(uint64_t id, Status status);
    bool set_description(uint64_t id, string description);
    bool set_subject(uint64_t id, string subject);
    bool set_priority(uint64_t id, Priority priority);

    // Displays all `Ticket`s.
    void display_tickets() const;

    bool exists(uint64_t id) const;
    bool get_status(uint64_t id, Status& buf) const;
    bool get_description(uint64_t id, string_view& buf) const;
    bool get_subject(uint64_t id, string_view& buf) const;
    bool get_priority(uint64_t id, Priority& priority) const;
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
int choose_number(int min, int max, string_view prompt = "Choice --> ");

void menu_create(TicketStore& db);
void menu_remove(TicketStore& db);
void menu_status(TicketStore& db);
void menu_description(TicketStore& db);
void menu_subject(TicketStore& db);

Priority choose_priority();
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

    mt19937 gen(42);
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

    while (choice != 10) {
        println(
            "===== Help Desk Ticket System =====\n"
            "[1]  Display All\n"
            "[2]  Create\n"
            "[3]  Delete\n"
            "[4]  Edit status\n"
            "[5]  Edit description\n"
            "[6]  Edit subject\n"
            "[7]  Edit priority\n"
            "[8]  Get Highest-Priority Open\n"
            "[9]  Get Ticket in Order of Opening\n"
            "[10] Exit"
        );

        choice = choose_number(1, 10);

        println();

        switch (choice) {
            case 1: println("Printing..."); db.display_tickets(); break;
            case 2: menu_create(db); break;
            case 3: menu_remove(db); break;
            case 4: menu_status(db); break;
            case 6: menu_description(db); break;
            case 7: menu_subject(db); break;
            case 8 ... 9: println("coming soon"); break;
            case 10: println("Exiting..."); break;
        }

        println();
    }


    return EXIT_SUCCESS; // :)
}

string_view status_to_string(const Status& status) {
    array statuses = {
        "Closed",
        "Open"
    };

    return statuses[static_cast<size_t>(status)];
}

string_view priority_to_string(const Priority& priority) {
    array priorities = {
        "Very Low",
        "Low",
        "Medium",
        "High",
        "Critical"
    };

    return priorities[static_cast<size_t>(priority)];
}

void Ticket::print() const {
    println(
        "Ticket {}:\n"
        "    Priority: {}\n"
        "    Subject: {}\n"
        "    Description: {}\n"
        "    Status: {}",
        id,
        status_to_string(status),
        subject,
        description,
        priority_to_string(priority)
    );
}

uint64_t TicketStore::create(TicketCreateInfo create_info) {
    uint64_t id = id_counter;
    id_counter += 1;

    size_t index = tickets.size();

    tickets.push_back(Ticket {
        .id = id,
        .priority = create_info.priority,
        .subject = create_info.subject,
        .description = create_info.description,
        .status = create_info.status,
        .generation = 0
    });

    id_map.emplace(id, index);

    if (create_info.status == Status::Open) {
        open_queue.push(QueueEvent {
            .id = id,
            .generation = 0
        });
    }

    return id;
}

bool TicketStore::remove(uint64_t id) {
    auto it = id_map.find(id);

    if (it == id_map.end()) {
        return false;
    }

    if (it->second != tickets.size() - 1) {
        tickets[it->second] = move(tickets[tickets.size() - 1]);
        id_map[tickets[it->second].id] = it->second;
    }

    tickets.pop_back();
    id_map.erase(it);

    return true;
}

bool TicketStore::set_status(uint64_t id, Status status) {
    auto it = id_map.find(id);

    if (it == id_map.end()) {
        return false;
    }

    Ticket& ticket = tickets[it->second];

    Status old_status = ticket.status;

    ticket.status = status;
    ticket.generation += 1;

    if (old_status == Status::Closed && status == Status::Open) {
        open_queue.push(QueueEvent {
            .id = id,
            .generation = ticket.generation
        });
    }

    return true;
}

bool TicketStore::set_description(uint64_t id, string description) {
    auto it = id_map.find(id);

    if (it == id_map.end()) {
        return false;
    }

    Ticket& ticket = tickets[it->second];

    ticket.description = description;
    ticket.generation += 1;

    return true;
}

bool TicketStore::set_subject(uint64_t id, string description) {
    auto it = id_map.find(id);

    if (it == id_map.end()) {
        return false;
    }

    Ticket& ticket = tickets[it->second];

    ticket.description = description;
    ticket.generation += 1;

    return true;
}

void TicketStore::display_tickets() const {
    for (const Ticket& ticket : tickets) {
        println();
        ticket.print();
    }
}

bool TicketStore::exists(uint64_t id) const {
    return id_map.find(id) != id_map.end();
}

bool TicketStore::get_status(uint64_t id, Status& buf) const {
    auto it = id_map.find(id);

    if (it == id_map.end()) {
        return false;
    }

    const Ticket& ticket = tickets[it->second];

    buf = ticket.status;

    return true;
}

bool TicketStore::get_description(uint64_t id, string_view& buf) const {
    auto it = id_map.find(id);

    if (it == id_map.end()) {
        return false;
    }

    const Ticket& ticket = tickets[it->second];

    buf = ticket.description;

    return true;
}

bool TicketStore::get_subject(uint64_t id, string_view& buf) const {
    auto it = id_map.find(id);

    if (it == id_map.end()) {
        return false;
    }

    const Ticket& ticket = tickets[it->second];

    buf = ticket.subject;

    return true;
}

bool TicketStore::get_priority(uint64_t id, Priority& buf) const {
    auto it = id_map.find(id);

    if (it == id_map.end()) {
        return false;
    }

    const Ticket& ticket = tickets[it->second];

    buf = ticket.priority;

    return true;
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
    println("CREATE");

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
    println("DELETE");

    int choice = choose_number(1, INT_MAX, "ID: ");

    if (db.remove(choice)) {
        println("\nDeleted.");
    } else {
        println("\nNot found.");
    }
}

void menu_status(TicketStore& db) {
    println("OPEN");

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
    println("DESCRIPTION");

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

void menu_subject(TicketStore& db) {
    println("SUBJECT");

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

    println("\n Done.");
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
