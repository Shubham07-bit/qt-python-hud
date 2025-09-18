cmake_minimum_required(VERSION 3.16)
project(DroneHUD VERSION 1.0.0 LANGUAGES CXX)

# Enable Qt features
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt6 components
find_package(Qt6 REQUIRED COMPONENTS Core Quick Network)

# Compiler-specific options
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -pedantic")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3 -DNDEBUG")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -O0 -DDEBUG")
endif()

# Enable sanitizers for debug builds (optional)
option(ENABLE_SANITIZERS "Enable AddressSanitizer and UBSanitizer" OFF)
if(ENABLE_SANITIZERS AND CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fsanitize=address -fsanitize=undefined")
endif()

# Source files
set(SOURCES
    main.cpp
    dronehud.cpp
)

set(HEADERS
    dronehud.h
)

# Include MAVLink headers
include_directories(mavlink/common)

# Create executable
qt6_add_executable(DroneHUD ${SOURCES} ${HEADERS} resources.qrc)

# Link Qt libraries
target_link_libraries(DroneHUD PRIVATE
    Qt6::Core
    Qt6::Quick
    Qt6::Network
)

# Platform-specific libraries
if(WIN32)
    target_link_libraries(DroneHUD PRIVATE ws2_32)
elseif(UNIX)
    target_link_libraries(DroneHUD PRIVATE pthread)
    # Explicitly link against system pthread to avoid snap conflicts
    target_link_libraries(DroneHUD PRIVATE /lib/x86_64-linux-gnu/libpthread.so.0)
endif()

# Testing support
option(ENABLE_TESTING "Enable unit testing" OFF)
if(ENABLE_TESTING)
    enable_testing()
    find_package(Qt6 REQUIRED COMPONENTS Test)
    
    add_executable(test_mavlink tests/test_mavlink.cpp src/mavlink_handler.cpp)
    target_link_libraries(test_mavlink Qt6::Test Qt6::Core)
    target_include_directories(test_mavlink PRIVATE src third_party/mavlink/common)
    
    add_executable(test_attitude tests/test_attitude.cpp src/dronehud.cpp)
    target_link_libraries(test_attitude Qt6::Test Qt6::Core Qt6::Network)
    target_include_directories(test_attitude PRIVATE src third_party/mavlink/common)
    
    add_test(NAME MavlinkTests COMMAND test_mavlink)
    add_test(NAME AttitudeTests COMMAND test_attitude)
endif()

# Installation
install(TARGETS DroneHUD
    BUNDLE DESTINATION .
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
)

# CPack configuration for packaging
set(CPACK_PACKAGE_NAME "DroneHUD")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Professional Drone HUD Application")
set(CPACK_PACKAGE_VENDOR "Your Company")

if(WIN32)
    set(CPACK_GENERATOR "NSIS")
elseif(APPLE)
    set(CPACK_GENERATOR "DragNDrop")
else()
    set(CPACK_GENERATOR "DEB;RPM")
endif()

include(CPack)