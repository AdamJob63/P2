#!/bin/bash
# Simple build script for testing

echo "Building shortest path test program..."

# Compile all source files
gcc -Iinclude -Ishortest_path/include -c src/main.c -o obj/main.o
gcc -Iinclude -Ishortest_path/include -c src/graph.c -o obj/graph.o  
gcc -Iinclude -Ishortest_path/include -c src/test_harness.c -o obj/test_harness.o
gcc -Iinclude -Ishortest_path/include -c src/benchmark.c -o obj/benchmark.o
gcc -Iinclude -Ishortest_path/include -c src/comparison.c -o obj/comparison.o
gcc -Iinclude -Ishortest_path/include -c src/dijkstra.c -o obj/dijkstra.o
gcc -Iinclude -Ishortest_path/include -c src/binary_heap.c -o obj/binary_heap.o
gcc -Iinclude -Ishortest_path/include -c src/pairing_heap.c -o obj/pairing_heap.o
gcc -Iinclude -Ishortest_path/include -c src/fib_heap.c -o obj/fib_heap.o

# Link everything
gcc -o bin/shortest_path_test obj/*.o -lm

echo "Build complete!"
echo "Usage: ./bin/shortest_path_test -h"