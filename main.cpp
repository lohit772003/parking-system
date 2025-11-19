#include <iostream>
#include <thread>
#include <chrono>
#include "ParkingLot.h"
#include "Floor.h"
#include "ParkingService.h"
#include "Vehicle.h"
#include "HourlyPricing.h"
#include "MockPaymentGateway.h"

int main() {
    ParkingLot* lot = new ParkingLot();
    lot->addFloor(new Floor(1, 2, 1, 1)); // floor 1: 2 compact,1 large,1 electric
    lot->addFloor(new Floor(2, 2, 1, 0)); // floor 2

    PricingStrategy* pricing = new HourlyPricing(10.0); // rate per hour
    PaymentProcessor* payment = new MockPaymentGateway();
    ParkingService service(lot, pricing, payment);

    Vehicle* v = new Vehicle("KA01AB1234", VehicleType::CAR);
    Ticket* t = service.vehicleEntry(v);
    if (!t) { std::cout << "No spot available\n"; return 0; }
    std::cout << "Ticket issued: " << t->getId() << " Spot: " << t->getSpotId() << std::endl;

    std::this_thread::sleep_for(std::chrono::seconds(1));

    std::string receipt = service.vehicleExit(t->getId(), "CARD");
    std::cout << "Exit payment receipt: " << receipt << std::endl;

    delete v;
    delete lot;
    delete pricing;
    delete payment;
    return 0;
}
