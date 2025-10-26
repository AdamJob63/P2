#include "../include/graph.h"
#include "../include/test_harness.h"
#include "../include/dijkstra.h"
#include "../include/binary_heap.h"
#include "../include/pairing_heap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

/**
 * Test Harness Implementation
 * Comprehensive performance testing framework for different heap implementations
 */

/**
 * Run complete performance test suite
 * Tests all available heap implementations with the given configuration
 * 
 * @param graph Graph to test on
 * @param config Test configuration parameters
 * @return Test results structure
 */
TestResults* run_performance_tests(Graph* graph, TestConfig* config) {
    if (graph == NULL || config == NULL) {
        fprintf(stderr, "Error: Invalid parameters for performance tests\n");
        return NULL;
    }
    
    printf("\n=== PERFORMANCE TEST SUITE ===\n");
    printf("Graph: %d vertices, %d edges\n", 
           get_graph_num_nodes(graph), get_graph_num_edges(graph));
    printf("Configuration: %d runs, %d queries per run\n", 
           config->num_runs, config->num_queries);
    printf("Output: %s\n", config->save_to_csv ? "CSV file" : "Console only");
    printf("===============================\n\n");
    
    // Generate query pairs
    QuerySet* queries = generate_query_pairs(graph, config->num_queries);
    if (queries == NULL) {
        fprintf(stderr, "Error: Failed to generate query pairs\n");
        return NULL;
    }
    
    if (config->verbose) {
        print_query_sample(queries, 5);
        printf("\n");
    }
    
    // Allocate results structure
    TestResults* results = malloc(sizeof(TestResults));
    if (results == NULL) {
        fprintf(stderr, "Error: Failed to allocate test results\n");
        free_query_set(queries);
        return NULL;
    }
    
    results->capacity = 3;  // Binary, Pairing, and potentially Fibonacci heap
    results->count = 0;
    results->results = malloc(results->capacity * sizeof(HeapPerformance));
    
    if (results->results == NULL) {
        fprintf(stderr, "Error: Failed to allocate results array\n");
        free(results);
        free_query_set(queries);
        return NULL;
    }
    
    // Test Binary Heap
    printf("Testing Binary Heap...\n");
    PerformanceStats binary_stats = test_binary_heap(graph, queries, config->num_runs);
    strcpy(results->results[results->count].heap_name, "Binary Heap");
    results->results[results->count].stats = binary_stats;
    results->count++;
    
    // Test Pairing Heap
    printf("\nTesting Pairing Heap...\n");
    PerformanceStats pairing_stats = test_pairing_heap(graph, queries, config->num_runs);
    strcpy(results->results[results->count].heap_name, "Pairing Heap");
    results->results[results->count].stats = pairing_stats;
    results->count++;
    
    // Test Fibonacci Heap (using the implementation from shortest_path/)
    printf("\nTesting Fibonacci Heap...\n");
    PerformanceStats fib_stats = test_fibonacci_heap(graph, queries, config->num_runs);
    strcpy(results->results[results->count].heap_name, "Fibonacci Heap");
    results->results[results->count].stats = fib_stats;
    results->count++;
    
    // Save results to CSV if requested
    if (config->save_to_csv) {
        const char* filename = (strlen(config->output_filename) > 0) ? 
                              config->output_filename : "performance_results.csv";
        save_results_to_csv(results, filename);
        printf("\nResults saved to: %s\n", filename);
    }
    
    // Cleanup
    free_query_set(queries);
    
    return results;
}

/**
 * Test Binary Heap performance
 * 
 * @param graph Graph to test on
 * @param queries Query pairs to run
 * @param num_runs Number of test repetitions
 * @return Performance statistics
 */
PerformanceStats test_binary_heap(Graph* graph, QuerySet* queries, int num_runs) {
    PerformanceStats stats = {0};
    
    if (graph == NULL || queries == NULL || num_runs <= 0) {
        fprintf(stderr, "Error: Invalid parameters for binary heap test\n");
        return stats;
    }
    
    double* run_times = malloc(num_runs * sizeof(double));
    if (run_times == NULL) {
        fprintf(stderr, "Error: Failed to allocate timing array\n");
        return stats;
    }
    
    printf("  Running %d test iterations...\n", num_runs);
    
    // Run multiple test iterations
    for (int run = 0; run < num_runs; run++) {
        clock_t start_time = clock();
        
        // Run all queries in this iteration
        for (int q = 0; q < queries->count; q++) {
            int source = queries->pairs[q].source;
            int target = queries->pairs[q].target;
            
            // Run Dijkstra with Binary Heap (using HEAP_TYPE_BINARY)
            dijkstra_result_t* result = dijkstra_run((graph_t*)graph, source, HEAP_TYPE_BINARY);
            
            if (result != NULL) {
                // We could check the distance to target here if needed
                // int distance = dijkstra_get_distance(result, target);
                dijkstra_result_free(result);
            }
        }
        
        clock_t end_time = clock();
        double elapsed_ms = ((double)(end_time - start_time)) / CLOCKS_PER_SEC * 1000.0;
        run_times[run] = elapsed_ms;
        
        printf("    Run %d: %.2f ms\n", run + 1, elapsed_ms);
    }
    
    // Calculate statistics
    stats.num_runs = num_runs;
    stats.num_queries = queries->count;
    stats.avg_runtime_ms = calculate_mean(run_times, num_runs);
    stats.std_dev_ms = calculate_std_dev(run_times, num_runs, stats.avg_runtime_ms);
    stats.min_runtime_ms = run_times[0];
    stats.max_runtime_ms = run_times[0];
    
    for (int i = 0; i < num_runs; i++) {
        if (run_times[i] < stats.min_runtime_ms) {
            stats.min_runtime_ms = run_times[i];
        }
        if (run_times[i] > stats.max_runtime_ms) {
            stats.max_runtime_ms = run_times[i];
        }
    }
    
    stats.memory_usage = get_current_memory_usage();
    
    printf("  Binary Heap Results:\n");
    printf("    Average: %.2f ms\n", stats.avg_runtime_ms);
    printf("    Std Dev: %.2f ms\n", stats.std_dev_ms);
    printf("    Range: %.2f - %.2f ms\n", stats.min_runtime_ms, stats.max_runtime_ms);
    
    free(run_times);
    return stats;
}

/**
 * Test Pairing Heap performance
 * 
 * @param graph Graph to test on
 * @param queries Query pairs to run
 * @param num_runs Number of test repetitions
 * @return Performance statistics
 */
PerformanceStats test_pairing_heap(Graph* graph, QuerySet* queries, int num_runs) {
    PerformanceStats stats = {0};
    
    if (graph == NULL || queries == NULL || num_runs <= 0) {
        fprintf(stderr, "Error: Invalid parameters for pairing heap test\n");
        return stats;
    }
    
    double* run_times = malloc(num_runs * sizeof(double));
    if (run_times == NULL) {
        fprintf(stderr, "Error: Failed to allocate timing array\n");
        return stats;
    }
    
    printf("  Running %d test iterations...\n", num_runs);
    
    // Run multiple test iterations
    for (int run = 0; run < num_runs; run++) {
        clock_t start_time = clock();
        
        // Run all queries in this iteration
        for (int q = 0; q < queries->count; q++) {
            int source = queries->pairs[q].source;
            int target = queries->pairs[q].target;
            
            // Run Dijkstra with Pairing Heap (using HEAP_TYPE_PAIRING)
            dijkstra_result_t* result = dijkstra_run((graph_t*)graph, source, HEAP_TYPE_PAIRING);
            
            if (result != NULL) {
                dijkstra_result_free(result);
            }
        }
        
        clock_t end_time = clock();
        double elapsed_ms = ((double)(end_time - start_time)) / CLOCKS_PER_SEC * 1000.0;
        run_times[run] = elapsed_ms;
        
        printf("    Run %d: %.2f ms\n", run + 1, elapsed_ms);
    }
    
    // Calculate statistics
    stats.num_runs = num_runs;
    stats.num_queries = queries->count;
    stats.avg_runtime_ms = calculate_mean(run_times, num_runs);
    stats.std_dev_ms = calculate_std_dev(run_times, num_runs, stats.avg_runtime_ms);
    stats.min_runtime_ms = run_times[0];
    stats.max_runtime_ms = run_times[0];
    
    for (int i = 0; i < num_runs; i++) {
        if (run_times[i] < stats.min_runtime_ms) {
            stats.min_runtime_ms = run_times[i];
        }
        if (run_times[i] > stats.max_runtime_ms) {
            stats.max_runtime_ms = run_times[i];
        }
    }
    
    stats.memory_usage = get_current_memory_usage();
    
    printf("  Pairing Heap Results:\n");
    printf("    Average: %.2f ms\n", stats.avg_runtime_ms);
    printf("    Std Dev: %.2f ms\n", stats.std_dev_ms);
    printf("    Range: %.2f - %.2f ms\n", stats.min_runtime_ms, stats.max_runtime_ms);
    
    free(run_times);
    return stats;
}

/**
 * Test Fibonacci Heap performance
 * 
 * @param graph Graph to test on
 * @param queries Query pairs to run
 * @param num_runs Number of test repetitions
 * @return Performance statistics
 */
PerformanceStats test_fibonacci_heap(Graph* graph, QuerySet* queries, int num_runs) {
    PerformanceStats stats = {0};
    
    if (graph == NULL || queries == NULL || num_runs <= 0) {
        fprintf(stderr, "Error: Invalid parameters for fibonacci heap test\n");
        return stats;
    }
    
    double* run_times = malloc(num_runs * sizeof(double));
    if (run_times == NULL) {
        fprintf(stderr, "Error: Failed to allocate timing array\n");
        return stats;
    }
    
    printf("  Running %d test iterations...\n", num_runs);
    
    // Run multiple test iterations
    for (int run = 0; run < num_runs; run++) {
        clock_t start_time = clock();
        
        // Run all queries in this iteration
        for (int q = 0; q < queries->count; q++) {
            int source = queries->pairs[q].source;
            int target = queries->pairs[q].target;
            
            // Run Dijkstra with Fibonacci Heap (using HEAP_TYPE_FIBONACCI)
            dijkstra_result_t* result = dijkstra_run((graph_t*)graph, source, HEAP_TYPE_FIBONACCI);
            
            if (result != NULL) {
                dijkstra_result_free(result);
            }
        }
        
        clock_t end_time = clock();
        double elapsed_ms = ((double)(end_time - start_time)) / CLOCKS_PER_SEC * 1000.0;
        run_times[run] = elapsed_ms;
        
        printf("    Run %d: %.2f ms\n", run + 1, elapsed_ms);
    }
    
    // Calculate statistics
    stats.num_runs = num_runs;
    stats.num_queries = queries->count;
    stats.avg_runtime_ms = calculate_mean(run_times, num_runs);
    stats.std_dev_ms = calculate_std_dev(run_times, num_runs, stats.avg_runtime_ms);
    stats.min_runtime_ms = run_times[0];
    stats.max_runtime_ms = run_times[0];
    
    for (int i = 0; i < num_runs; i++) {
        if (run_times[i] < stats.min_runtime_ms) {
            stats.min_runtime_ms = run_times[i];
        }
        if (run_times[i] > stats.max_runtime_ms) {
            stats.max_runtime_ms = run_times[i];
        }
    }
    
    stats.memory_usage = get_current_memory_usage();
    
    printf("  Fibonacci Heap Results:\n");
    printf("    Average: %.2f ms\n", stats.avg_runtime_ms);
    printf("    Std Dev: %.2f ms\n", stats.std_dev_ms);
    printf("    Range: %.2f - %.2f ms\n", stats.min_runtime_ms, stats.max_runtime_ms);
    
    free(run_times);
    return stats;
}

/**
 * Calculate mean of values
 * 
 * @param values Array of values
 * @param count Number of values
 * @return Mean value
 */
double calculate_mean(double* values, int count) {
    if (values == NULL || count <= 0) return 0.0;
    
    double sum = 0.0;
    for (int i = 0; i < count; i++) {
        sum += values[i];
    }
    
    return sum / count;
}

/**
 * Calculate standard deviation
 * 
 * @param values Array of values
 * @param count Number of values
 * @param mean Mean value (pre-calculated)
 * @return Standard deviation
 */
double calculate_std_dev(double* values, int count, double mean) {
    if (values == NULL || count <= 1) return 0.0;
    
    double sum_squared_diff = 0.0;
    for (int i = 0; i < count; i++) {
        double diff = values[i] - mean;
        sum_squared_diff += diff * diff;
    }
    
    return sqrt(sum_squared_diff / (count - 1));
}

/**
 * Calculate percentile
 * 
 * @param values Array of values (must be sorted)
 * @param count Number of values
 * @param percentile Percentile to calculate (0.0 to 1.0)
 * @return Percentile value
 */
double calculate_percentile(double* values, int count, double percentile) {
    if (values == NULL || count <= 0 || percentile < 0.0 || percentile > 1.0) {
        return 0.0;
    }
    
    if (count == 1) return values[0];
    
    // Simple implementation: find index and interpolate if needed
    double index = percentile * (count - 1);
    int lower_index = (int)index;
    int upper_index = lower_index + 1;
    
    if (upper_index >= count) {
        return values[count - 1];
    }
    
    if (lower_index == index) {
        return values[lower_index];
    }
    
    // Linear interpolation
    double fraction = index - lower_index;
    return values[lower_index] + fraction * (values[upper_index] - values[lower_index]);
}

/**
 * Print formatted results to console
 * 
 * @param results Test results structure
 */
void print_performance_results(TestResults* results) {
    if (results == NULL || results->results == NULL) {
        printf("No results to display\n");
        return;
    }
    
    printf("\n========== PERFORMANCE RESULTS ==========\n");
    
    for (int i = 0; i < results->count; i++) {
        HeapPerformance* perf = &results->results[i];
        PerformanceStats* stats = &perf->stats;
        
        printf("\n%s:\n", perf->heap_name);
        printf("  Runs: %d\n", stats->num_runs);
        printf("  Queries per run: %d\n", stats->num_queries);
        printf("  Average time: %.2f ms\n", stats->avg_runtime_ms);
        printf("  Standard deviation: %.2f ms\n", stats->std_dev_ms);
        printf("  Min time: %.2f ms\n", stats->min_runtime_ms);
        printf("  Max time: %.2f ms\n", stats->max_runtime_ms);
        printf("  Throughput: %.1f queries/sec\n", 
               (stats->num_queries * 1000.0) / stats->avg_runtime_ms);
        
        if (stats->memory_usage > 0) {
            printf("  Memory usage: %.1f KB\n", stats->memory_usage / 1024.0);
        }
    }
    
    printf("\n==========================================\n");
}

/**
 * Print comparison table
 * 
 * @param results Test results structure
 */
void print_comparison_table(TestResults* results) {
    if (results == NULL || results->count < 2) {
        printf("Need at least 2 heap results for comparison\n");
        return;
    }
    
    printf("\n========== COMPARISON TABLE ==========\n");
    printf("%-15s | %10s | %10s | %10s | %12s\n", 
           "Heap", "Avg (ms)", "StdDev", "Throughput", "Speedup");
    printf("--------|------------|----------|------------|------------\n");
    
    // Use first result as baseline for speedup calculation
    double baseline_time = results->results[0].stats.avg_runtime_ms;
    
    for (int i = 0; i < results->count; i++) {
        PerformanceStats* stats = &results->results[i].stats;
        double throughput = (stats->num_queries * 1000.0) / stats->avg_runtime_ms;
        double speedup = baseline_time / stats->avg_runtime_ms;
        
        printf("%-15s | %10.2f | %10.2f | %10.1f | %12.2fx\n",
               results->results[i].heap_name,
               stats->avg_runtime_ms,
               stats->std_dev_ms,
               throughput,
               speedup);
    }
    
    printf("======================================\n");
}

/**
 * Save results to CSV file
 * 
 * @param results Test results structure
 * @param filename Output filename
 */
void save_results_to_csv(TestResults* results, const char* filename) {
    if (results == NULL || filename == NULL) {
        fprintf(stderr, "Error: Invalid parameters for CSV export\n");
        return;
    }
    
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error: Cannot create CSV file '%s'\n", filename);
        return;
    }
    
    // Write CSV header
    fprintf(file, "Heap,Runs,Queries,AvgTime_ms,StdDev_ms,MinTime_ms,MaxTime_ms,Throughput_qps,Memory_KB\n");
    
    // Write data rows
    for (int i = 0; i < results->count; i++) {
        HeapPerformance* perf = &results->results[i];
        PerformanceStats* stats = &perf->stats;
        double throughput = (stats->num_queries * 1000.0) / stats->avg_runtime_ms;
        double memory_kb = stats->memory_usage / 1024.0;
        
        fprintf(file, "%s,%d,%d,%.2f,%.2f,%.2f,%.2f,%.1f,%.1f\n",
                perf->heap_name,
                stats->num_runs,
                stats->num_queries,
                stats->avg_runtime_ms,
                stats->std_dev_ms,
                stats->min_runtime_ms,
                stats->max_runtime_ms,
                throughput,
                memory_kb);
    }
    
    fclose(file);
    printf("CSV results saved to: %s\n", filename);
}

/**
 * Free test results memory
 * 
 * @param results Test results to free
 */
void free_test_results(TestResults* results) {
    if (results == NULL) return;
    
    free(results->results);
    free(results);
}

/**
 * Get current memory usage (simplified implementation)
 * 
 * @return Memory usage in bytes
 */
size_t get_current_memory_usage() {
    // Simplified implementation - in a real system you'd use platform-specific APIs
    // For Windows: GetProcessMemoryInfo()
    // For Linux: parse /proc/self/status
    return 0;  // Placeholder
}

/**
 * Reset memory tracking
 */
void reset_memory_tracking() {
    // Placeholder - would reset memory counters in a real implementation
}

/**
 * Run correctness tests
 * 
 * @return true if all tests pass
 */
bool run_correctness_tests() {
    printf("Running correctness tests...\n");
    
    // Create a small test graph
    Graph* test_graph = create_sample_graph();
    if (test_graph == NULL) {
        printf("Failed to create test graph\n");
        return false;
    }
    
    bool all_passed = true;
    
    // Test each heap implementation
    heap_type_t heap_types[] = {HEAP_TYPE_BINARY, HEAP_TYPE_PAIRING, HEAP_TYPE_FIBONACCI};
    const char* heap_names[] = {"Binary", "Pairing", "Fibonacci"};
    
    for (int h = 0; h < 3; h++) {
        printf("  Testing %s heap correctness...\n", heap_names[h]);
        
        // Run Dijkstra from vertex 0
        dijkstra_result_t* result = dijkstra_run((graph_t*)test_graph, 0, heap_types[h]);
        
        if (result == NULL) {
            printf("    FAILED: NULL result\n");
            all_passed = false;
            continue;
        }
        
        // Check some expected distances (based on our sample graph)
        bool heap_passed = true;
        
        if (dijkstra_get_distance(result, 0) != 0) {
            printf("    FAILED: Distance to self should be 0\n");
            heap_passed = false;
        }
        
        if (dijkstra_get_distance(result, 1) != 7) {
            printf("    FAILED: Expected distance to vertex 1 = 7, got %d\n", 
                   dijkstra_get_distance(result, 1));
            heap_passed = false;
        }
        
        if (heap_passed) {
            printf("    PASSED\n");
        } else {
            all_passed = false;
        }
        
        dijkstra_result_free(result);
    }
    
    free_graph(test_graph);
    
    if (all_passed) {
        printf("All correctness tests PASSED ✓\n");
    } else {
        printf("Some correctness tests FAILED ✗\n");
    }
    
    return all_passed;
}

/**
 * Verify single Dijkstra run correctness
 * 
 * @param graph Graph to test
 * @param source Source vertex
 * @param heap_impl Heap interface (currently unused - using heap_type instead)
 * @return true if results are correct
 */
bool verify_dijkstra_correctness(Graph* graph, int source, HeapInterface heap_impl) {
    // For now, just test with Fibonacci heap
    dijkstra_result_t* result = dijkstra_run((graph_t*)graph, source, HEAP_TYPE_FIBONACCI);
    
    if (result == NULL) {
        return false;
    }
    
    // Basic checks
    bool is_correct = (dijkstra_get_distance(result, source) == 0);
    
    dijkstra_result_free(result);
    return is_correct;
}