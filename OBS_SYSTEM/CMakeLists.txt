cmake_minimum_required(VERSION 3.16)
project(obs_system VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

include_directories(
    include
    include/users
    include/gui
    include/auth
    include/layers
    include/services/student
    include/services/academician
    include/storage
)

file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(obs_system ${SOURCES})

target_link_libraries(obs_system PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/data DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
