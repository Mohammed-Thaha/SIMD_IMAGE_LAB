CXX=g++
CXXFLAGS=-std=c++17 -O3 -Wall -Wextra
HWY_FLAGS=$(shell pkg-config --cflags --libs libhwy)
INCLUDES=-I. -Iexternal/stb
DEFINES=-DIMAGE_DIR=\"$(CURDIR)/images\"

all: scalar highway

scalar:
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(DEFINES) src/using_scalar.cpp -o scalar
highway:
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(DEFINES) src/using_highway.cpp $(HWY_FLAGS) -o highway
run-scalar: scalar
	./scalar
run-highway: highway
	./highway
clean:
	rm -rf scalar highway images/grayscale_highway.png images/grayscale_scalar.png
