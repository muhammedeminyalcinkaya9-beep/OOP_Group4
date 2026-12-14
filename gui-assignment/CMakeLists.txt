cmake_minimum_required(VERSION 3.19)
project(gui-assignment LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(gui-assignment
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    Car.cpp Car.h ElectricCar.cpp ElectricCar.h Motorcycle.cpp Motorcycle.h ParkingLot.cpp ParkingLot.h ParkingSpot.cpp ParkingSpot.h README.txt Vehicle.cpp Vehicle.h
    README.md
    .gitignore
)

target_link_libraries(gui-assignment
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS gui-assignment
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET gui-assignment
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
