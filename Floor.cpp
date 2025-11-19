#include "Floor.h"
#include "ParkingSpot.h"
#include <sstream>

Floor::Floor(int number, int compactCount, int largeCount, int electricCount): floorNo(number) {
    int id = number * 100; // simple id scheme
    for (int i=0;i<compactCount;i++) spots.push_back(new ParkingSpot(id++, SpotType::COMPACT));
    for (int i=0;i<largeCount;i++) spots.push_back(new ParkingSpot(id++, SpotType::LARGE));
    for (int i=0;i<electricCount;i++) spots.push_back(new ParkingSpot(id++, SpotType::ELECTRIC));
}

Floor::~Floor() {
    for (auto p: spots) delete p;
}

ParkingSpot* Floor::getAvailableSpot(VehicleType type) {
    for (auto s: spots) {
        if (s->isFree()) return s;
    }
    return nullptr;
}

const std::vector<ParkingSpot*>& Floor::getSpots() const { return spots; }
