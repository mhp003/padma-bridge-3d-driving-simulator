CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -pedantic
INCLUDES = -Iinclude
GL_LIBS = -lglut -lGLU -lGL
SOURCES = main.cpp src/Simulation.cpp src/Renderer.cpp

.PHONY: all clean test
all: PadmaBridgeSimulator

PadmaBridgeSimulator: $(SOURCES) include/Simulation.h include/Renderer.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SOURCES) -o $@ $(GL_LIBS)

simulation_tests: tests/simulation_tests.cpp src/Simulation.cpp include/Simulation.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) tests/simulation_tests.cpp src/Simulation.cpp -o $@

test: simulation_tests
	./simulation_tests

clean:
	rm -f PadmaBridgeSimulator simulation_tests
