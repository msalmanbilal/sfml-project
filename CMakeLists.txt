cmake_minimum_required(VERSION 3.15)
project(sfml-project VERSION 1.0 LANGUAGES CXX)

# Require C++17 or higher
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find SFML version 3
set(SFML_DIR "C:/Users/Faizan/Downloads/SFML-3.1.0-windows-vc17-64-bit/SFML-3.1.0/lib/cmake/SFML")
find_package(SFML 3 COMPONENTS Graphics Window System Audio Network REQUIRED)

# Replace main.cpp with your actual source file name(s)
add_executable(sfml-project game.cpp)

# Link SFML libraries
target_link_libraries(sfml-project PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio SFML::Network)
