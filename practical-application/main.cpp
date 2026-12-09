#include <cstdint>



enum class Priority {
    VeryLow,
    Low,
    Medium,
    High,
    Critical
};

struct Ticket {
    uint64_t id;
    Priority priority;
    
};
