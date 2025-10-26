#ifndef BENCHMARK_H
#define BENCHMARK_H

#include "test_harness.h"
#include "graph.h"
#include "types.h"

// Benchmark suite management
BenchmarkSuite* create_benchmark_suite();                                      // Create new benchmark suite
void free_benchmark_suite(BenchmarkSuite* suite);                              // Clean up benchmark suite memory
void add_graph_to_suite(BenchmarkSuite* suite, const char* graph_file);        // Add a graph file to test suite
void add_query_config_to_suite(BenchmarkSuite* suite, int query_count);        // Add a query count configuration

// Benchmark execution
BenchmarkResult* run_benchmark(BenchmarkSuite* suite, const char* graph_file, int query_count);  // Run single benchmark
void run_complete_benchmark_suite(BenchmarkSuite* suite);                      // Run all configured benchmarks

// Result analysis and reporting 
void generate_performance_plots(BenchmarkSuite* suite);                        // Create charts and graphs from results
void generate_comparison_report(BenchmarkSuite* suite);                        // Generate comprehensive analysis report
void export_benchmark_data(BenchmarkSuite* suite, const char* format);         // Export data in various formats

// Memory usage tracking across benchmarks 
void start_memory_profiling();                                                 // Begin memory usage tracking
void stop_memory_profiling();                                                  // End memory usage tracking  
size_t get_peak_memory_usage();                                                // Get highest memory usage during tests

#endif
