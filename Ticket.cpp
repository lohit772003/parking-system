#include "Ticket.h"
#include <chrono>
#include <sstream>

Ticket::Ticket(const std::string& id, int spotId_, const std::string& plate)
: ticketId(id), spotId(spotId_), vehicleNumber(plate), entryTime(std::chrono::system_clock::now()), price(0.0), exited(false) {}

void Ticket::markExit() {
    exitTime = std::chrono::system_clock::now();
    exited = true;
}

void Ticket::setPrice(double p) { price = p; }

std::string Ticket::getId() const { return ticketId; }
std::chrono::system_clock::time_point Ticket::getEntryTime() const { return entryTime; }
std::chrono::system_clock::time_point Ticket::getExitTime() const { return exitTime; }
double Ticket::getPrice() const { return price; }
int Ticket::getSpotId() const { return spotId; }
std::string Ticket::getVehicleNumber() const { return vehicleNumber; }
bool Ticket::hasExited() const { return exited; }
