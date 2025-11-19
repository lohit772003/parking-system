#include "ParkingLot.h"
#include <algorithm>

ParkingLot::ParkingLot() {}

ParkingLot::~ParkingLot() {
    for (auto f: floors) delete f;
}

ParkingSpot* ParkingLot::getAvailableSpot(VehicleType type) {
    for (auto f: floors) {
        ParkingSpot* s = f->getAvailableSpot(type);
        if (s) return s;
    }
    return nullptr;
}

bool ParkingLot::occupySpot(int spotId, Vehicle* v) {
    for (auto f: floors) {
        for (auto s: f->getSpots()) {
            if (s->getId() == spotId) return s->assignVehicle(v);
        }
    }
    return false;
}

void ParkingLot::freeSpot(int spotId) {
    for (auto f: floors) {
        for (auto s: f->getSpots()) {
            if (s->getId() == spotId) { s->removeVehicle(); return; }
        }
    }
}

void ParkingLot::addFloor(Floor* f) { floors.push_back(f); }
