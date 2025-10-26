#include "../include/benchmark.h"
#include "../include/graph.h"
#include "../include/test_harness.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/**
 * Benchmark Suite Implementation
 * Comprehensive benchmarking for different heap implementations
 */

/**
 * Create a new benchmark suite
 * 
 * @return Benchmark suite structure
 */
BenchmarkSuite* create_benchmark_suite() {
    BenchmarkSuite* suite = malloc(sizeof(BenchmarkSuite));
    if (suite == NULL) {
        fprintf(stderr, "Error: Failed to allocate benchmark suite\n");
        return NULL;
    }
    
    suite->graph_files = NULL;
    suite->num_graphs = 0; 
    suite->query_counts = NULL;
    suite->num_query_configs = 0;
    suite->runs_per_test = 3;  // Default
    suite->compare_all_heaps = true;
    strcpy(suite->output_dir, "results");
    
    return suite;
}

/**
 * Free benchmark suite memory
 * 
 * @param suite Benchmark suite to free
 */
void free_benchmark_suite(BenchmarkSuite* suite) {
    if (suite == NULL) return;
    
    // Free graph file names
    if (suite->graph_files != NULL) {
        for (int i = 0; i < suite->num_graphs; i++) {
            free(suite->graph_files[i]);
        }
        free(suite->graph_files);
    }
    
    // Free query count configurations
    free(suite->query_counts);
    
    free(suite);
}

/**
 * Add a graph file to the benchmark suite
 * 
 * @param suite Benchmark suite
 * @param graph_file Path to graph file
 */
void add_graph_to_suite(BenchmarkSuite* suite, const char* graph_file) {
    if (suite == NULL || graph_file == NULL) return;
    
    // Reallocate graph files array
    suite->graph_files = realloc(suite->graph_files, 
                                (suite->num_graphs + 1) * sizeof(char*));
    
    if (suite->graph_files == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for graph files\n");
        return;
    }
    
    // Allocate and copy filename
    size_t len = strlen(graph_file) + 1;
    suite->graph_files[suite->num_graphs] = malloc(len);
    strcpy(suite->graph_files[suite->num_graphs], graph_file);
    
    suite->num_graphs++;
    
    printf("Added graph to benchmark suite: %s\n", graph_file);
}

/**
 * Add a query count configuration to the benchmark suite
 * 
 * @param suite Benchmark suite
 * @param query_count Number of queries to test
 */
void add_query_config_to_suite(BenchmarkSuite* suite, int query_count) {
    if (suite == NULL || query_count <= 0) return;
    
    // Reallocate query counts array
    suite->query_counts = realloc(suite->query_counts,
                                 (suite->num_query_configs + 1) * sizeof(int));
    
    if (suite->query_counts == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for query configs\n");
        return;
    }
    
    suite->query_counts[suite->num_query_configs] = query_count;
    suite->num_query_configs++;
    
    printf("Added query configuration: %d queries\n", query_count);  
}

/**
 * Run a single benchmark
 * 
 * @param suite Benchmark suite configuration
 * @param graph_file Graph file to test
 * @param query_count Number of queries to run
 * @return Benchmark result
 */
BenchmarkResult* run_benchmark(BenchmarkSuite* suite, const char* graph_file, int query_count) {
    if (suite == NULL || graph_file == NULL || query_count <= 0) {
        return NULL;
    }
    
    printf("\n========== BENCHMARK: %s ==========\n", graph_file);
    printf("Query count: %d, Runs per test: %d\n", query_count, suite->runs_per_test);
    
    // Load graph
    Graph* graph = load_dimacs_graph(graph_file);
    if (graph == NULL) {
        printf("Failed to load graph %s, using sample graph\n", graph_file);
        graph = create_sample_graph();
        if (graph == NULL) {
            fprintf(stderr, "Error: Failed to create any graph\n");
            return NULL;
        }
    }
    
    print_graph_stats(graph);
    
    // Allocate benchmark result
    BenchmarkResult* result = malloc(sizeof(BenchmarkResult));
    if (result == NULL) {
        fprintf(stderr, "Error: Failed to allocate benchmark result\n");
        free_graph(graph);
        return NULL;
    }
    
    // Extract graph name from file path
    const char* graph_name = strrchr(graph_file, '/');
    if (graph_name == NULL) {
        graph_name = strrchr(graph_file, '\\');  // Windows path
    }
    if (graph_name == NULL) {
        graph_name = graph_file;
    } else {
        graph_name++;  // Skip the slash
    }
    
    strcpy(result->graph_name, graph_name);
    result->num_nodes = get_graph_num_nodes(graph);
    result->num_edges = get_graph_num_edges(graph);
    result->query_count = query_count;
    result->num_heaps = 3;  // Binary, Pairing, Fibonacci
    
    // Allocate heap performance results
    result->heap_performances = malloc(result->num_heaps * sizeof(HeapPerformance));
    if (result->heap_performances == NULL) {
        fprintf(stderr, "Error: Failed to allocate heap performance array\n");
        free(result);
        free_graph(graph);
        return NULL;
    }
    
    // Set up test configuration
    TestConfig config = {
        .num_runs = suite->runs_per_test,
        .num_queries = query_count,
        .verbose = false,  // Keep benchmark output clean
        .save_to_csv = false  // We'll handle CSV output at suite level
    };
    
    // Run performance tests
    TestResults* test_results = run_performance_tests(graph, &config);
    
    if (test_results != NULL && test_results->count >= 3) {
        // Copy results to benchmark result structure
        for (int i = 0; i < 3 && i < test_results->count; i++) {
            result->heap_performances[i] = test_results->results[i];
        }
        
        free_test_results(test_results);
    } else {
        fprintf(stderr, "Warning: Performance tests failed or incomplete\n");
        // Initialize with zero values
        for (int i = 0; i < result->num_heaps; i++) {
            memset(&result->heap_performances[i], 0, sizeof(HeapPerformance));
        }
    }
    
    free_graph(graph);
    
    printf("Benchmark completed for %s\n", graph_file);
    return result;
}

/**
 * Run complete benchmark suite
 * 
 * @param suite Benchmark suite to run
 */
void run_complete_benchmark_suite(BenchmarkSuite* suite) {
    if (suite == NULL) {
        fprintf(stderr, "Error: Benchmark suite is NULL\n");
        return;
    }
    
    printf("\n===== RUNNING COMPLETE BENCHMARK SUITE =====\n");
    printf("Graphs: %d\n", suite->num_graphs);
    printf("Query configurations: %d\n", suite->num_query_configs);
    printf("Total benchmarks: %d\n", suite->num_graphs * suite->num_query_configs);
    printf("Output directory: %s\n", suite->output_dir);
    printf("=============================================\n");
    
    // If no graphs specified, use sample graph
    if (suite->num_graphs == 0) {
        printf("No graph files specified, adding sample graph test\n");
        add_graph_to_suite(suite, "sample_graph");
    }
    
    // If no query configurations specified, use defaults
    if (suite->num_query_configs == 0) {
        printf("No query configurations specified, using defaults\n");
        add_query_config_to_suite(suite, 100);   // Small test
        add_query_config_to_suite(suite, 1000);  // Project requirement minimum
    }
    
    int total_benchmarks = 0;
    int completed_benchmarks = 0;
    
    // Run all combinations of graphs and query counts
    for (int g = 0; g < suite->num_graphs; g++) {
        for (int q = 0; q < suite->num_query_configs; q++) {
            total_benchmarks++;
            
            printf("\n[%d/%d] Running benchmark...\n", 
                   completed_benchmarks + 1, total_benchmarks);
            
            BenchmarkResult* result = run_benchmark(suite, 
                                                   suite->graph_files[g], 
                                                   suite->query_counts[q]);
            
            if (result != NULL) {
                // Print summary
                printf("\nBenchmark Summary:\n");
                printf("  Graph: %s (%d nodes, %d edges)\n", 
                       result->graph_name, result->num_nodes, result->num_edges);
                printf("  Queries: %d\n", result->query_count);
                
                // Find fastest heap
                double min_time = result->heap_performances[0].stats.avg_runtime_ms;
                int fastest_heap = 0;
                
                for (int h = 1; h < result->num_heaps; h++) {
                    if (result->heap_performances[h].stats.avg_runtime_ms < min_time) {
                        min_time = result->heap_performances[h].stats.avg_runtime_ms;
                        fastest_heap = h;
                    }
                }
                
                printf("  Fastest: %s (%.2f ms)\n", 
                       result->heap_performances[fastest_heap].heap_name,
                       min_time);
                
                // Save individual result (placeholder)
                // In a full implementation, you'd save to CSV or database
                
                free(result->heap_performances);
                free(result);
                
                completed_benchmarks++;
            } else {
                printf("Benchmark failed!\n");
            }
        }
    }
    
    printf("\n===== BENCHMARK SUITE COMPLETED =====\n");
    printf("Completed: %d/%d benchmarks\n", completed_benchmarks, total_benchmarks);
    printf("=====================================\n");
    
    // Generate summary report
    generate_comparison_report(suite);
}

/**
 * Generate performance plots (placeholder)
 * 
 * @param suite Benchmark suite with results
 */
void generate_performance_plots(BenchmarkSuite* suite) {
    if (suite == NULL) return;
    
    printf("\n=== GENERATING PERFORMANCE PLOTS ===\n");
    printf("Output directory: %s\n", suite->output_dir);
    
    // This would generate actual plots in a full implementation
    // For now, just print instructions for manual plotting
    
    printf("\nTo generate plots:\n");
    printf("1. Import the CSV results into Excel, Python, or R\n");
    printf("2. Create line plots showing:\n");
    printf("   - Runtime vs. Graph Size (nodes/edges)\n");
    printf("   - Runtime vs. Number of Queries\n");
    printf("   - Throughput comparison (queries/second)\n");
    printf("3. Create bar charts for speedup comparisons\n");
    printf("4. Save plots as PNG/PDF in %s/ directory\n", suite->output_dir);
    
    printf("\nSuggested plot types:\n");
    printf("- Line plot: X=Graph Size, Y=Runtime, Series=Heap Type\n");
    printf("- Bar chart: X=Heap Type, Y=Average Runtime\n");
    printf("- Scatter plot: X=Queries, Y=Throughput\n");
    
    printf("====================================\n");
}

/**
 * Generate comprehensive comparison report
 * 
 * @param suite Benchmark suite with results
 */
void generate_comparison_report(BenchmarkSuite* suite) {
    if (suite == NULL) return;
    
    printf("\n=== COMPARISON REPORT ===\n");
    
    // Summary statistics (placeholder - in a real implementation, 
    // you'd aggregate results from all benchmarks)
    
    printf("\nHeap Performance Summary:\n");
    printf("Based on %d graph(s) with %d query configuration(s)\n", 
           suite->num_graphs, suite->num_query_configs);
    
    printf("\nTheoretical vs. Practical Performance:\n");
    printf("┌─────────────────┬─────────────────┬─────────────────┬─────────────────┐\n");
    printf("│ Heap Type       │ Insert          │ Extract-Min     │ Decrease-Key    │\n");
    printf("├─────────────────┼─────────────────┼─────────────────┼─────────────────┤\n");
    printf("│ Binary Heap     │ O(log n)        │ O(log n)        │ O(log n)        │\n");
    printf("│ Pairing Heap    │ O(1)            │ O(log n)*       │ O(1)*           │\n");
    printf("│ Fibonacci Heap  │ O(1)            │ O(log n)*       │ O(1)*           │\n");
    printf("└─────────────────┴─────────────────┴─────────────────┴─────────────────┘\n");
    printf("* Amortized time complexity\n");
    
    printf("\nRecommendations:\n");
    printf("• For sparse graphs: Fibonacci or Pairing heaps may be better\n");
    printf("• For dense graphs: Binary heap simplicity might be preferable\n");
    printf("• For small graphs: Performance differences may be negligible\n");
    printf("• Consider memory usage and implementation complexity\n");
    
    printf("\nNext Steps:\n");
    printf("1. Run benchmarks with real DIMACS road network data\n");
    printf("2. Test with 1000+ query pairs (project requirement)\n");
    printf("3. Generate performance plots for visual analysis\n");
    printf("4. Document findings in final report\n");
    
    printf("=========================\n");
}

/**
 * Export benchmark data in specified format
 * 
 * @param suite Benchmark suite with results
 * @param format Output format ("csv", "json", "xml")
 */
void export_benchmark_data(BenchmarkSuite* suite, const char* format) {
    if (suite == NULL || format == NULL) return;
    
    printf("\n=== EXPORTING BENCHMARK DATA ===\n");
    printf("Format: %s\n", format);
    printf("Output directory: %s\n", suite->output_dir);
    
    if (strcmp(format, "csv") == 0) {
        printf("Exporting to CSV format...\n");
        // Implementation would write CSV files
        printf("Files to be created:\n");
        printf("- %s/benchmark_summary.csv\n", suite->output_dir);
        printf("- %s/heap_comparison.csv\n", suite->output_dir);
        printf("- %s/runtime_details.csv\n", suite->output_dir);
    } else if (strcmp(format, "json") == 0) {
        printf("Exporting to JSON format...\n");
        printf("File to be created: %s/benchmark_results.json\n", suite->output_dir);
    } else {
        printf("Unsupported format: %s\n", format);
        printf("Supported formats: csv, json\n");
    }
    
    printf("================================\n");
}

/**
 * Memory usage tracking functions (placeholder implementations)
 */

void start_memory_profiling() {
    printf("Memory profiling started\n");
    // In a real implementation, this would set up memory tracking
}

void stop_memory_profiling() {
    printf("Memory profiling stopped\n");
    // In a real implementation, this would finalize memory tracking
}

size_t get_peak_memory_usage() {
    // In a real implementation, this would return actual peak memory usage
    return 0;  // Placeholder
}