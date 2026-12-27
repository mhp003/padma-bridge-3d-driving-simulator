cmake_minimum_required(VERSION 3.16)
project(PadmaBridgeSimulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

add_executable(PadmaBridgeSimulator main.cpp src/Simulation.cpp src/Renderer.cpp)
target_include_directories(PadmaBridgeSimulator PRIVATE include)
target_link_libraries(PadmaBridgeSimulator PRIVATE GLUT::GLUT OpenGL::GL OpenGL::GLU)

add_executable(simulation_tests tests/simulation_tests.cpp src/Simulation.cpp)
target_include_directories(simulation_tests PRIVATE include)
enable_testing()
add_test(NAME simulation_logic COMMAND simulation_tests)
