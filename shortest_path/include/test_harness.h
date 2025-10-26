#ifndef TEST_HARNESS_H
#define TEST_HARNESS_H

#include <time.h>
#include <stdbool.h>
#include "dijkstra.h"
#include "heap_interface.h"
#include "types.h"

// Core testing functions 
TestResults* run_performance_tests(Graph* graph, TestConfig* config);  // Run complete test suite
void free_test_results(TestResults* results);                          // Clean up test results memory

// Individual heap tests 
PerformanceStats test_binary_heap(Graph* graph, QuerySet* queries, int num_runs);   // Test binary heap performance
PerformanceStats test_pairing_heap(Graph* graph, QuerySet* queries, int num_runs);  // Test pairing heap performance
PerformanceStats test_fibonacci_heap(Graph* graph, QuerySet* queries, int num_runs); // Test fibonacci heap performance

// Statistical functions
double calculate_mean(double* values, int count);                          // Compute average of values
double calculate_std_dev(double* values, int count, double mean);          // Compute standard deviation
double calculate_percentile(double* values, int count, double percentile); // Compute percentile 

// Result output functions
void print_performance_results(TestResults* results);        // Print formatted results to console
void save_results_to_csv(TestResults* results, const char* filename);  // Export to CSV for graphing
void print_comparison_table(TestResults* results);           // Print side-by-side comparison table

// Memory tracking
size_t get_current_memory_usage();        // Get current process memory usage
void reset_memory_tracking();             // Reset memory tracking counters

// Correctness testing 
bool run_correctness_tests();                                  // Run comprehensive correctness tests
bool verify_dijkstra_correctness(Graph* graph, int source, HeapInterface heap_impl);  // Verify single Dijkstra run

#endif
