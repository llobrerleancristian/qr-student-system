cmake_minimum_required(VERSION 3.10)
project(qr-student-system)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/main.cpp
    src/Student.cpp
    src/StudentDatabase.cpp
    src/QRCodeGenerator.cpp
    src/QRCodeScanner.cpp
    src/MenuSystem.cpp
)

# Create executable
add_executable(qr-student-system ${SOURCES})

# Link math library
target_link_libraries(qr-student-system m)

# Output directory
set_target_properties(qr-student-system PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
