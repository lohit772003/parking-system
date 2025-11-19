#include "ParkingSpot.h"

ParkingSpot::ParkingSpot(int id_, SpotType type_): id(id_), type(type_), occupied(false), vehicle(nullptr) {}

bool ParkingSpot::isFree() const { return !occupied; }
SpotType ParkingSpot::getType() const { return type; }

bool ParkingSpot::assignVehicle(Vehicle* v) {
    if (occupied) return false;
    vehicle = v;
    occupied = true;
    return true;
}

void ParkingSpot::removeVehicle() {
    vehicle = nullptr;
    occupied = false;
}

int ParkingSpot::getId() const { return id; }
