CXX := g++
CXXFLAGS := -std=c++11 -O2 -Wall -Wextra

# Sources
SOURCES := src/main.cpp src/Tga.cpp src/Image.cpp src/Blend.cpp

# Default build
all: project2.out

project2.out: $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $@ $(SOURCES)

.PHONY: run clean tasks

run: project2.out
	./project2.out

# Milestone 2 tasks 11–13
tasks: project2.out
	@mkdir -p output

	./project2.out output/part11.tga input/layer1.tga multiply input/pattern1.tga

	./project2.out output/part12.tga input/car.tga subtract input/layer2.tga

	./project2.out output/part13.tga input/layer1.tga multiply input/pattern2.tga screen input/text.tga

clean:
	$(RM) project2.out
