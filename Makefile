CXX      ?= g++
CXXFLAGS ?= -std=c++11 -Wall -Wextra -O1
TEST_SRC := $(wildcard tests/*.cpp)

.PHONY: benchmark test test-asan clean

benchmark:
	$(CXX) -std=c++11 -O2 -o benchmark main.cpp

test:
	$(CXX) $(CXXFLAGS) -o run_tests $(TEST_SRC)
	./run_tests

# Same suite under AddressSanitizer/UBSan to catch leaks, double frees and UB.
test-asan:
	$(CXX) $(CXXFLAGS) -g -fsanitize=address,undefined -o run_tests_asan $(TEST_SRC)
	./run_tests_asan

clean:
	rm -f benchmark run_tests run_tests_asan
