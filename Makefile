CXX = g++
CXXFLAGS = -O2 -std=c++17 -Wall

all: code

code: code.cpp
	$(CXX) $(CXXFLAGS) -o code code.cpp

clean:
	rm -f code
