CC = gcc
CXX = g++
CFLAGS = -Wall -O2 -I./src
CXXFLAGS = -Wall -O2 -I./src -std=c++17

C_SRC = src/pqc_core.c src/utils.c
ASM_SRC = src/asm_math.S
CXX_SRC = src/qkd_sim.cpp tests/main_test.cpp

OBJ = $(C_SRC:.c=.o) $(ASM_SRC:.S=.o) $(CXX_SRC:.cpp=.o)

TARGET = quantum_sim

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

%.o: %.S
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f src/*.o tests/*.o $(TARGET) qkd_results.csv