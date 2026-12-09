#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <vector>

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
};

struct TicketCreateInfo {
    Priority priority;
    string subject;
    string description;
};

struct TicketStore {
    vector<Ticket> tickets;
};

int main(int argc, const char** argv) {

    
    return EXIT_SUCCESS;
}
