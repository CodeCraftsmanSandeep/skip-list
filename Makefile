CXX := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Iinclude -Ibenchmarks
BUILD := build

.PHONY: all demo test bench clean

all: demo

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/demo: examples/demo.cpp src/skip_list.cpp include/skip_list.hpp | $(BUILD)
	$(CXX) $(CXXFLAGS) examples/demo.cpp src/skip_list.cpp -o $@

$(BUILD)/correctness: tests/correctness.cpp src/skip_list.cpp include/skip_list.hpp | $(BUILD)
	$(CXX) $(CXXFLAGS) tests/correctness.cpp src/skip_list.cpp -o $@

demo: $(BUILD)/demo
	./$(BUILD)/demo

test: $(BUILD)/correctness
	./$(BUILD)/correctness

bench:
	python3 benchmarks/run_benchmark.py --tests 1000

clean:
	rm -rf $(BUILD) benchmarks/output
