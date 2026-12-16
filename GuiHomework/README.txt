Parking Lot Simulator - Console Version

Files:
- Vehicle.h / Vehicle.cpp
- Car.h / Car.cpp
- ElectricCar.h / ElectricCar.cpp
- Motorcycle.h / Motorcycle.cpp
- ParkingSpot.h / ParkingSpot.cpp
- ParkingLot.h / ParkingLot.cpp
- main.cpp

Example compilation with g++ (C++11):

g++ -std=c++11 main.cpp Vehicle.cpp Car.cpp ElectricCar.cpp Motorcycle.cpp ParkingSpot.cpp ParkingLot.cpp -o parkinglot

Run:
./parkinglot

Notes:
- ElectricCar is derived from Car.
- Car and ElectricCar can park in Car spots.
- Only ElectricCar can park in Electric spots.
- Only Motorcycle can park in Motorcycle spots.
- ElectricCars can charge only while parked in Electric spots.
- Charging status is shown in the console parking lot display.
- Plates are shown in the parking lot, e.g. 06ABC4545.
