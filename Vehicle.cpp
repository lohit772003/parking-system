#include "Vehicle.h"

Vehicle::Vehicle(const std::string& plate, VehicleType type): plateNumber(plate), type(type) {}

std::string Vehicle::getPlateNumber() const { return plateNumber; }
VehicleType Vehicle::getType() const { return type; }
