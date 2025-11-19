#include "HourlyPricing.h"
#include <chrono>
#include <cmath>

HourlyPricing::HourlyPricing(double rate): ratePerHour(rate) {}

double HourlyPricing::calculatePrice(const Ticket& ticket) {
    using namespace std::chrono;
    auto end = ticket.hasExited() ? ticket.getExitTime() : system_clock::now();
    auto diff = duration_cast<hours>(end - ticket.getEntryTime()).count();
    long hours = std::max<long>(1, diff);
    return ratePerHour * hours;
}
