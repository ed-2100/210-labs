#pragma once

#include <string_view>
#include <string>
#include <cstdint>
#include <vector>
#include <unordered_map>
#include <queue>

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

// Helper function to convert a given `Status` to a 
std::string_view status_to_string(const Status& status);
std::string_view priority_to_string(const Priority& priority);

// The `Ticket` struct.
//
// Holds all info on a given ticket.
struct Ticket {
    uint64_t id;
    Priority priority;
    std::string subject;
    std::string description;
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
    std::string subject;
    std::string description;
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
    std::vector<Ticket> tickets;
    uint64_t id_counter = 1;

    std::unordered_map<uint64_t, size_t> id_map;
    std::queue<QueueEvent> open_queue;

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
    bool set_description(uint64_t id, std::string description);
    bool set_subject(uint64_t id, std::string subject);
    bool set_priority(uint64_t id, Priority priority);
    bool pop_queue(uint64_t& id);

    // Displays all `Ticket`s.
    void display_tickets() const;

    bool exists(uint64_t id) const;
    bool get_status(uint64_t id, Status& buf) const;
    bool get_description(uint64_t id, std::string_view& buf) const;
    bool get_subject(uint64_t id, std::string_view& buf) const;
    bool get_priority(uint64_t id, Priority& priority) const;
};
