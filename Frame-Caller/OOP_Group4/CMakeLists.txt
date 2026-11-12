cmake_minimum_required(VERSION 3.21)

project(OOP_Group4 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_PREFIX_PATH "D:/Qt/6.12.0/mingw_64")

find_package(Qt6 6.12 REQUIRED COMPONENTS Core Gui Qml Quick QuickControls2)

qt_standard_project_setup(REQUIRES 6.12)

qt_add_executable(OOP_Group4
        main.cpp
        FrameCaller.h
        FrameCaller.cpp
)

qt_add_qml_module(OOP_Group4
        URI OOP_Group4
        VERSION 1.0
        QML_FILES
        qml/Main.qml
        qml/HomeScreen.qml
        qml/StudentLogin.qml
        qml/AcademicianLogin.qml
        qml/StudentDashboard.qml
        qml/AcademicianDashboard.qml
)

target_link_libraries(OOP_Group4 PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Qml
        Qt6::Quick
        Qt6::QuickControls2
)