cmake_minimum_required(VERSION 3.10)
project(A_star CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Raylib Dependency ---
# This is the modern CMake approach. It will find Raylib if it was installed
# via a package manager (like Homebrew on macOS) or if Raylib's own
# `make install` was used.
find_package(raylib CONFIG)

if (NOT raylib_FOUND)
    message(STATUS "raylib not found via find_package. Falling back to local directory for Windows.")
    # Fallback to the method of using the 'External' directory, common for Windows.
    # This requires the user to place the correct libraries in External/raylib/lib
    set(RAYLIB_INCLUDE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/External/raylib/include)
    set(RAYLIB_LIB_PATH ${CMAKE_CURRENT_SOURCE_DIR}/External/raylib/lib)
    include_directories(${RAYLIB_INCLUDE_PATH})
    find_library(RAYLIB_LIBRARY_FILE NAMES raylib HINTS ${RAYLIB_LIB_PATH})

    if (NOT RAYLIB_LIBRARY_FILE)
        message(FATAL_ERROR "Could not find Raylib. For macOS, install with 'brew install raylib'. For Windows, ensure raylib.lib is in 'External/raylib/lib'.")
    endif()
    set(RAYLIB_LIBRARIES ${RAYLIB_LIBRARY_FILE})
else()
    message(STATUS "Found raylib via find_package (common for macOS/Linux).")
endif()


# --- Source Files ---
# Add all your source files here
add_executable(A_star
    Source/main.cpp
    Source/level.cpp
)

# --- Linking ---
# Link the Raylib library to your executable
if(raylib_FOUND)
    # Modern CMake way (macOS/Linux)
    target_link_libraries(A_star PRIVATE raylib)
else()
    # Legacy way (Windows from local folder)
    target_link_libraries(A_star PRIVATE ${RAYLIB_LIBRARIES})
endif()


# --- Platform-Specific Post-Build Steps ---
# On Windows, copy the DLL to the executable's directory for convenience.
# This ensures the program can run when built with VS Code/CMake on Windows.
if(WIN32)
    add_custom_command(TARGET A_star POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/raylib.dll"
            "$<TARGET_FILE_DIR:A_star>"
        COMMENT "Copying raylib.dll to build directory")
endif()

# Copy assets directory to the build output directory
add_custom_command(TARGET A_star POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:A_star>/assets"
    COMMENT "Copying assets to build directory")
