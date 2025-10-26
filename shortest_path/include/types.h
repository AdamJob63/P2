#ifndef TYPES_H
#define TYPES_H

#include <stdbool.h>
#include <stddef.h>

/**
 * Common Type Definitions
 * 
 * This file contains all shared type definitions to avoid conflicts
 * between different modules in the shortest path project.
 */

/* ========== Forward Declarations ========== */
struct graph_t;
struct graph_edge;

/* ========== Graph Types ========== */

/**
 * Graph type alias for compatibility
 * Uses the graph_t structure defined in dijkstra.h
 */
typedef struct graph_t Graph;

/**
 * Query pair structure for testing
 * Represents one source-destination pair for Dijkstra algorithm testing
 */
typedef struct {
    int source;  // Source vertex ID (0-based)
    int target;  // Target vertex ID (0-based)
} QueryPair;

/**
 * Query set structure
 * Collection of query pairs for batch testing
 */
typedef struct {
    QueryPair* pairs;    // Dynamic array of query pairs
    int count;           // Current number of queries
    int capacity;        // Maximum capacity of array
} QuerySet;

/* ========== Heap Types ========== */

/**
 * Heap type enumeration
 * Determines which heap implementation to use for Dijkstra's algorithm
 */
typedef enum {
    HEAP_TYPE_FIBONACCI = 0,
    HEAP_TYPE_BINARY = 1,
    HEAP_TYPE_PAIRING = 2
} heap_type_t;

/* ========== Performance Testing Types ========== */

/**
 * Performance measurement results
 * Contains timing and statistical information for heap performance
 */
typedef struct {
    double avg_runtime_ms;      // Average execution time across all runs
    double std_dev_ms;          // Standard deviation (measure of consistency)
    double min_runtime_ms;      // Best-case performance
    double max_runtime_ms;      // Worst-case performance  
    int num_runs;               // Number of test iterations performed
    int num_queries;            // Number of source-destination pairs tested
    size_t memory_usage;        // Memory consumption in bytes
} PerformanceStats;

/**
 * Individual heap performance results
 * Associates a heap name with its performance statistics
 */
typedef struct {
    char heap_name[50];         // Name of heap being tested ("BinaryHeap", "PairingHeap", etc.)
    PerformanceStats stats;     // Performance data for this heap
} HeapPerformance;

/**
 * Test results collection
 * Contains performance results for multiple heap implementations
 */
typedef struct {
    HeapPerformance* results;   // Dynamic array of test results for different heaps
    int count;                  // Current number of heap results stored
    int capacity;               // Maximum capacity of results array
} TestResults;

/**
 * Test configuration parameters
 * Controls how performance tests are executed
 */
typedef struct {
    int num_runs;               // Number of times to repeat each test (for averaging)
    int num_queries;            // Number of source-destination pairs to generate
    bool verbose;               // Whether to print detailed progress information
    bool save_to_csv;           // Whether to export results to CSV file
    char output_filename[256];  // Filename for CSV output
} TestConfig;

/* ========== Benchmark Types ========== */

/**
 * Individual benchmark run result
 * Contains results for testing one graph with one query configuration
 */
typedef struct {
    char graph_name[256];        // Name of the graph file used in this benchmark
    int num_nodes;               // Number of vertices in the graph
    int num_edges;               // Number of edges in the graph  
    int query_count;             // Number of queries used in this test run
    HeapPerformance* heap_performances;  // Array of performance results for each heap type
    int num_heaps;               // Number of heap types tested in this run
} BenchmarkResult;

/**
 * Benchmark suite configuration
 * Defines a complete set of benchmarks to run
 */
typedef struct {
    char** graph_files;          // Array of DIMACS graph file paths to test
    int num_graphs;              // Number of graphs in the test suite
    int* query_counts;           // Array of different query counts to test 
    int num_query_configs;       // Number of different query count configurations
    int runs_per_test;           // Number of repetitions for each test case (for statistical significance)
    char output_dir[256];        // Directory where results and plots will be saved
    bool compare_all_heaps;      // Whether to test all heap types or just specific ones
} BenchmarkSuite;

/* ========== Comparison Analysis Types ========== */

/**
 * Heap comparison analysis data
 * Contains comparative metrics for different heap implementations
 */
typedef struct {
    char heap_name[50];              // Name of the heap being analyzed ("BinaryHeap", "PairingHeap")
    double speedup_factor;           // Performance improvement relative to binary heap 
    double memory_efficiency;        // Memory usage relative to binary heap 
    bool supports_decrease_key;      // Whether this heap efficiently supports decrease-key operations
    const char* best_use_case;       // Recommended scenario for using this heap 
} HeapComparison;

#endif // TYPES_H