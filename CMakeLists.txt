cmake_minimum_required(VERSION 3.10)
project(RayTracer)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Automatically collect all source files from the src directory
file(GLOB_RECURSE SOURCES "src/*.cpp")
file(GLOB_RECURSE EXT_SOURCES "C:/BigProjects/LinAlg/src/code/*.cpp")

# Create executable with main.cpp and all source files
add_executable(RayTracer main.cpp ${SOURCES} ${EXT_SOURCES} "include/geometry/Ray.h" "src/geometry/Ray.cpp" "scenes/practicingJson/traversingScene.cpp")

# Tell CMake where to look for header files
target_include_directories(RayTracer PRIVATE include)

# Tell CMake where to look for external header files
target_include_directories(RayTracer SYSTEM PRIVATE "C:/BigProjects/LinAlg/src/include")