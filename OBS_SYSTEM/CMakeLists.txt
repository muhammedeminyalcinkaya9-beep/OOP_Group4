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

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

qt_standard_project_setup(REQUIRES 6.5)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/ui")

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
    include/services/academician/CourseOperationsService
    include/services/academician/ExamOperationsService
    include/services/academician/AdvisorOperationsService
    include/services/academician/UserOperationsService
    include/storage
)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp")
file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS "include/*.h")
file(GLOB_RECURSE UI_FILES CONFIGURE_DEPENDS "ui/*.ui")

qt_add_executable(obs_system
    ${SOURCES}
    ${HEADERS}
    ${UI_FILES}
)

target_link_libraries(obs_system PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)

file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/data")
file(GLOB DATA_FILES "${CMAKE_CURRENT_SOURCE_DIR}/data/*")
foreach(DATA_FILE ${DATA_FILES})
    get_filename_component(DATA_NAME "${DATA_FILE}" NAME)
    if(NOT EXISTS "${CMAKE_CURRENT_BINARY_DIR}/data/${DATA_NAME}")
        file(COPY "${DATA_FILE}" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/data")
    endif()
endforeach()
