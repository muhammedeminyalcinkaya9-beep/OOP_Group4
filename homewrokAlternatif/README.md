# CENG 201 - GUI Assignment: Parking Lot Simulator

Desktop GUI application built with C++ and Qt Widgets on top of the provided object-oriented Parking Lot starter model (`Vehicle`, `Car`, `ElectricCar`, `Motorcycle`, `ParkingSpot`, `ParkingLot`).

## Environment & Kit Used

- **Qt Version:** Qt 6 (compatible with both Qt 6.x and Qt 5.12+)
- **Compiler / Kit:** Apple Clang (`clang++`, C++17) / Desktop macOS `arm64` Kit (CMake)
- **Build System:** CMake (`>= 3.16`)

## Build & Run Instructions

### Option 1: Using Qt Creator
1. Open `CMakeLists.txt` in **Qt Creator**.
2. Select an installed Desktop Kit (Qt 6 or Qt 5).
3. Click **Configure Project**, then press **Build** and **Run** (`Ctrl+R` / `Cmd+R`).

### Option 2: Using Command Line (CMake)
```bash
cmake -B build
cmake --build build
./build/Homework
```

## Features
- **Parking Lot Grid:** Displays all 9 parking spots (`Car`, `Electric`, `Motorcycle`) with color-coded spot types and distinct visual states for `EMPTY`, `OCCUPIED` (with vehicle plate), and `CHARGING`.
- **Add Vehicle Dialog:** Separate `QDialog` (`AddVehicleDialog`) for registering `Car`, `Electric Car`, and `Motorcycle` instances with empty-plate and duplicate-plate validation.
- **Park & Remove Vehicles:** Delegates all parking rules and state transitions directly to `ParkingLot` / `ParkingSpot`, showing clear `QMessageBox` feedback on invalid operations.
- **Electric Vehicle Charging:** Allows starting and stopping charging only for an `ElectricCar` parked in an `Electric` spot, automatically stopping charging if the vehicle leaves the spot.
