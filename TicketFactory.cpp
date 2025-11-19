#include "TicketFactory.h"
#include <sstream>
#include <iomanip>
#include <random>

static std::string randomId() {
    static std::mt19937_64 rng((unsigned)time(nullptr));
    std::stringstream ss;
    ss << std::hex << rng();
    return ss.str();
}

Ticket* TicketFactory::createTicket(Vehicle* v, int spotId) {
    return new Ticket(randomId(), spotId, v->getPlateNumber());
}
