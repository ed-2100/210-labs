// COMSC-210 | Labs 40 through 42 | Edwin Burwell

#include "ticketstore.hpp"

#include <cstdint>
#include <print>

using namespace std;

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
        priority_to_string(priority),
        subject,
        description,
        status_to_string(status)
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

        open_pqueue.push(PriorityQueueEvent {
            .id = id,
            .generation = 0,
            .priority = create_info.priority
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

        open_pqueue.push(PriorityQueueEvent {
            .id = id,
            .generation = ticket.generation,
            .priority = ticket.priority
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

bool TicketStore::set_subject(uint64_t id, string subject) {
    auto it = id_map.find(id);

    if (it == id_map.end()) {
        return false;
    }

    Ticket& ticket = tickets[it->second];

    ticket.subject = subject;
    ticket.generation += 1;

    return true;
}

bool TicketStore::set_priority(uint64_t id, Priority priority) {
    auto it = id_map.find(id);

    if (it == id_map.end()) {
        return false;
    }

    Ticket& ticket = tickets[it->second];

    ticket.priority = priority;
    ticket.generation += 1;

    return true;
}

void TicketStore::display_all() const {
    for (const Ticket& ticket : tickets) {
        println();
        ticket.print();
    }
}

bool TicketStore::display_ticket(uint64_t id) const {
    auto it = id_map.find(id);

    if (it == id_map.end()) {
        return false;
    }

    const Ticket& ticket = tickets[it->second];

    ticket.print();

    return true;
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

bool TicketStore::pop_queue(uint64_t& id) {
    while (!open_queue.empty()) {
        QueueEvent event = open_queue.front();

        open_queue.pop();

        auto it = id_map.find(event.id);

        if (it == id_map.end()) {
            continue;
        }

        Ticket& ticket = tickets[it->second];

        if (ticket.generation != event.generation) {
            continue;
        }

        ticket.generation += 1;

        id = event.id;

        return true;
    }

    return false;
}

bool TicketStore::pop_pqueue(uint64_t& id) {
    while (!open_pqueue.empty()) {
        PriorityQueueEvent event = open_pqueue.top();

        open_pqueue.pop();

        auto it = id_map.find(event.id);

        if (it == id_map.end()) {
            continue;
        }

        Ticket& ticket = tickets[it->second];

        if (ticket.generation != event.generation) {
            continue;
        }

        ticket.generation += 1;

        id = event.id;

        return true;
    }

    return false;
}

bool PriorityQueueEvent::operator<(const PriorityQueueEvent& rhs) const {
    return priority < rhs.priority;
}
