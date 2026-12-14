# Parking Lot Simulator

CENG 201 - Object-Oriented Programming  
GUI Assignment

## Project Overview

A desktop parking lot management application developed using C++ and Qt Widgets. The application integrates the provided object-oriented parking lot model with an interactive graphical user interface.

## Features

- Dynamic vehicle registration
- Support for cars, electric cars and motorcycles
- Interactive parking spot selection
- Vehicle parking and removal
- Electric vehicle charging control
- Automatic parking statistics
- Turkish license plate validation
- Duplicate plate prevention
- Error handling and input validation
- Dynamic visual updates
- Modern dark-themed interface

## Development Environment

- Language: C++
- Framework: Qt Widgets
- Qt Version: 6.12.0
- IDE: Qt Creator 20.0.2
- Compiler: MinGW 13.1.0 (64-bit)
- Build System: CMake
- Platform: Windows

## Build and Run

1. Install Qt 6.5 or later with a compatible desktop compiler kit.
2. Open CMakeLists.txt using Qt Creator.
3. Select a compatible Desktop Qt kit.
4. Configure the project.
5. Build the project using Ctrl+B.
6. Run the application using Ctrl+R.

## Parking Rules

- Cars can only use Car spots.
- Electric cars can use Car and Electric spots.
- Motorcycles can only use Motorcycle spots.
- Electric cars can only charge in Electric spots.
- Charging automatically stops when a vehicle leaves its spot.

## Architecture

The application uses the provided Vehicle, Car, ElectricCar, Motorcycle, ParkingSpot and ParkingLot classes. The graphical interface interacts with the existing model without duplicating its parking logic.