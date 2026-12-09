cmake_minimum_required(VERSION 3.21)
project(obs_system VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(WIN32 AND EXISTS "D:/Qt/6.12.0/mingw_64")
    set(CMAKE_PREFIX_PATH "D:/Qt/6.12.0/mingw_64")
elseif(APPLE AND EXISTS "/opt/homebrew/opt/qt")
    list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew/opt/qt")
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Qml Quick QuickControls2)

qt_standard_project_setup(REQUIRES 6.5)
if(POLICY QTP0004)
    qt_policy(SET QTP0004 NEW)
endif()

include_directories(
    include
    include/users
    include/gui
    include/auth
    include/layers
    include/services/student/GeneralOperationsService
    include/services/student/CourseAndSemesterService
    include/services/student/UserService
    include/services/academician/GeneralOperationsService
    include/services/academician/CourseAndSemesterService
    include/services/academician/UserService
    include/storage
)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp")
file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS "include/*.h")

qt_add_executable(obs_system
    ${SOURCES}
    ${HEADERS}
)

qt_add_qml_module(obs_system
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

target_link_libraries(obs_system PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Qml
    Qt6::Quick
    Qt6::QuickControls2
)

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/data DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
