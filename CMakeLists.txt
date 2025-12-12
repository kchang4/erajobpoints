cmake_minimum_required(VERSION 3.15)
project(UnlockJobPoints VERSION 3.0.0 LANGUAGES CXX)

# C++ Standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Windows-specific settings
if(WIN32)
    add_definitions(-D_WIN32_WINNT=0x0601)
    add_definitions(-DWIN32_LEAN_AND_MEAN)
    add_definitions(-DNOMINMAX)
endif()

# Find Ashita SDK (relative to plugin location)
set(ASHITA_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../sdk")

# Source files
set(SOURCES
    UnlockJobPoints.cpp
)

set(HEADERS
    UnlockJobPoints.h
)

# Create shared library (DLL)
add_library(${PROJECT_NAME} SHARED ${SOURCES} ${HEADERS})

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE
    ${ASHITA_SDK_DIR}
)

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    kernel32
)

# Set output directory
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../"
    OUTPUT_NAME "unlockjobpoints"
    SUFFIX ".dll"
)

# MSVC-specific settings
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE
        /W4
        /WX-
        /wd4100  # unreferenced formal parameter
        /wd4201  # nonstandard extension: nameless struct/union
    )
    
    # Set subsystem to Windows
    set_target_properties(${PROJECT_NAME} PROPERTIES
        LINK_FLAGS "/SUBSYSTEM:WINDOWS"
    )
endif()
