# Smart Parking System (C++)

LLD project demonstrating OOP, SOLID, and Design Patterns (Factory, Strategy, Singleton).
Includes a mock payment gateway (authorize/capture with idempotency) and a simple CLI simulation.

## Structure
- `include/` - header files
- `src/` - implementation files and `main.cpp`
- `docs/` - UML diagrams and screenshots
- `CMakeLists.txt` - build configuration

## How to build
```bash
mkdir build
cd build
cmake ..
make
./smart_parking
```

## Features
- Multi-floor parking lot model
- Ticket generation using Factory pattern
- Pricing engine (HourlyPricing) using Strategy pattern
- Mock payment gateway with idempotency support
- Simple CLI simulation in main.cpp

## Notes for resume
- Implemented core LLD in C++ with clear separation of headers and sources.
- Used SOLID principles and small design patterns; provided unit-test hooks and easy extension points.
