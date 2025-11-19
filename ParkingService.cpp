#include "ParkingService.h"
#include "TicketFactory.h"
#include <iostream>
#include <chrono>

ParkingService::ParkingService(ParkingLot* lot_, PricingStrategy* strategy, PaymentProcessor* payment_)
: lot(lot_), pricing(strategy), payment(payment_) {}

ParkingService::~ParkingService() {
    for (auto &p : activeTickets) delete p.second;
}

Ticket* ParkingService::vehicleEntry(Vehicle* v) {
    ParkingSpot* spot = lot->getAvailableSpot(v->getType());
    if (!spot) return nullptr;
    bool ok = spot->assignVehicle(v);
    if (!ok) return nullptr;
    Ticket* t = TicketFactory::createTicket(v, spot->getId());
    activeTickets[t->getId()] = t;
    return t;
}

std::string ParkingService::vehicleExit(const std::string& ticketId, const std::string& paymentMethod) {
    auto it = activeTickets.find(ticketId);
    if (it == activeTickets.end()) return "TICKET_NOT_FOUND";
    Ticket* t = it->second;
    t->markExit();
    double amount = pricing->calculatePrice(*t);
    t->setPrice(amount);
    std::string idem = ticketId;
    std::string auth = payment->authorize(amount, idem);
    if (auth == "") return "AUTH_FAIL";
    std::string receipt = payment->capture(auth);
    lot->freeSpot(t->getSpotId());
    activeTickets.erase(it);
    delete t;
    return receipt;
}
