// COMSC-210 | Labs 40 through 42 | Edwin Burwell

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

// Helper function to convert a given `Status` to something printable.
//
// ### Arguments
//
//  - `status`: The status to convert.
//
// ### Returns
//
// The printable value.
std::string_view status_to_string(const Status& status);

// Helper function to convert a given `Priority` to something printable.
//
// ### Arguments
//
//  - `priority`: The priority to convert.
//
// ### Returns
//
// The printable value.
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

// The `QueueEvent` struct.
//
// Represents a Closed -> Open state change.
struct QueueEvent {
    uint64_t id;
    uint64_t generation;
};

// The `PriorityQueueEvent` struct.
//
// Represents a Closed -> Open state change.
// Also contains metadata about the priority of the ticket that changed.
struct PriorityQueueEvent {
    uint64_t id;
    uint64_t generation;
    Priority priority;

    bool operator<(const PriorityQueueEvent& rhs) const;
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
    std::priority_queue<PriorityQueueEvent> open_pqueue;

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

    // Removes a ticket from the `TicketStore`.
    //
    // ### Arguements
    //
    //  - `id`: The ID of the ticket to be removed.
    //
    // ### Returns
    //
    // A boolean value, where true means the ticket was successfully removed.
    bool remove(uint64_t id);

    // Takes a ticket in order of opening off the queue.
    //
    // ### Arguments
    //
    //  - `id`: A destination to store the id, if present.
    //
    // ### Returns
    //
    // A boolean value, where true means a ticket was successfully popped.
    bool pop_queue(uint64_t& id);

    // Takes a ticket in order of priority off the priority queue.
    //
    // ### Arguments
    //
    //  - `id`: A destination to store the id, if present.
    //
    // ### Returns
    //
    // A boolean value, where true means a ticket was successfully popped.
    bool pop_pqueue(uint64_t& id);

    // Displays all tickets.
    void display_all() const;

    // Displays the specified ticket.
    //
    // ### Arguments
    //
    //  - `id`: The ID of the ticket to display.
    //
    // ### Returns
    //
    // A boolean value, where true means the
    // ticket was successfully displayed.
    bool display_ticket(uint64_t id) const; 

    // Checks if a ticket exists.
    //
    // ### Arguments
    //
    //  - `id`: The ID of the ticket to check on.
    //
    // ### Returns
    //
    // A boolean value, where true means found.
    bool exists(uint64_t id) const;

    // ===================
    // ===== GETTERS =====
    // ===================

    bool get_status(uint64_t id, Status& buf) const;
    bool get_description(uint64_t id, std::string_view& buf) const;
    bool get_subject(uint64_t id, std::string_view& buf) const;
    bool get_priority(uint64_t id, Priority& priority) const;

    // ===================
    // ===== SETTERS =====
    // ===================

    bool set_status(uint64_t id, Status status);
    bool set_description(uint64_t id, std::string description);
    bool set_subject(uint64_t id, std::string subject);
    bool set_priority(uint64_t id, Priority priority);
};
