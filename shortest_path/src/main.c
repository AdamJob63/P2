#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graph.h"
#include "test_harness.h"
#include "comparison.h"
#include "benchmark.h"

/**
 * Unified Shortest Path Performance Testing Suite
 * Tests Fibonacci, Binary, and Pairing heap implementations
 */

void print_usage(const char* program_name) {
    printf("Usage: %s [options]\n", program_name);
    printf("Options:\n");
    printf("  -f <file>     Load DIMACS graph file\n");
    printf("  -q <num>      Number of queries (default: 1000)\n");
    printf("  -r <num>      Number of test runs (default: 5)\n");
    printf("  -o <file>     Output CSV file (default: results.csv)\n");
    printf("  -b            Run full benchmark suite\n");
    printf("  -c            Run correctness tests only\n");
    printf("  -v            Verbose output\n");
    printf("  -h            Show this help\n");
    printf("\nExamples:\n");
    printf("  %s                          # Run with sample graph\n", program_name);
    printf("  %s -f data.gr -q 2000       # Test with specific graph and query count\n", program_name);
    printf("  %s -b                       # Run complete benchmark suite\n", program_name);
    printf("  %s -c                       # Run correctness tests only\n", program_name);
}

int main(int argc, char* argv[]) {
    // Default configuration
    char graph_file[256] = "";
    char output_file[256] = "results.csv";
    int num_queries = 1000;
    int num_runs = 5;
    bool run_benchmark = false;
    bool run_correctness_only = false;
    bool verbose = false;
    
    // Parse command line arguments
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-f") == 0 && i + 1 < argc) {
            strcpy(graph_file, argv[++i]);
        } else if (strcmp(argv[i], "-q") == 0 && i + 1 < argc) {
            num_queries = atoi(argv[++i]);
        } else if (strcmp(argv[i], "-r") == 0 && i + 1 < argc) {
            num_runs = atoi(argv[++i]);
        } else if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            strcpy(output_file, argv[++i]);
        } else if (strcmp(argv[i], "-b") == 0) {
            run_benchmark = true;
        } else if (strcmp(argv[i], "-c") == 0) {
            run_correctness_only = true;
        } else if (strcmp(argv[i], "-v") == 0) {
            verbose = true;
        } else if (strcmp(argv[i], "-h") == 0) {
            print_usage(argv[0]);
            return 0;
        } else {
            printf("Unknown option: %s\n", argv[i]);
            print_usage(argv[0]);
            return 1;
        }
    }
    
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║        SHORTEST PATH ALGORITHM PERFORMANCE TESTING        ║\n");
    printf("║           Fibonacci vs Binary vs Pairing Heaps            ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n\n");
    
    // Run correctness tests first
    if (run_correctness_only) {
        printf("Running correctness tests only...\n");
        bool passed = run_correctness_tests();
        return passed ? 0 : 1;
    }
    
    printf("Starting comprehensive performance testing...\n");
    if (!run_correctness_tests()) {
        printf("⚠️  Warning: Some correctness tests failed!\n");
        printf("Continuing with performance tests...\n\n");
    } else {
        printf("✅ All correctness tests passed!\n\n");
    }
    
    if (run_benchmark) {
        // Run full benchmark suite
        printf("=== RUNNING FULL BENCHMARK SUITE ===\n");
        
        BenchmarkSuite* suite = create_benchmark_suite();
        if (suite == NULL) {
            fprintf(stderr, "Error: Failed to create benchmark suite\n");
            return 1;
        }
        
        suite->runs_per_test = num_runs;
        strcpy(suite->output_dir, "results");
        
        // Add graph files if specified
        if (strlen(graph_file) > 0) {
            add_graph_to_suite(suite, graph_file);
        }
        
        // Add query configurations
        add_query_config_to_suite(suite, 100);    // Small test
        add_query_config_to_suite(suite, num_queries);  // Main test
        
        if (num_queries < 2000) {
            add_query_config_to_suite(suite, 2000);  // Large test
        }
        
        // Run complete suite
        run_complete_benchmark_suite(suite);
        
        // Generate reports
        generate_performance_plots(suite);
        export_benchmark_data(suite, "csv");
        
        free_benchmark_suite(suite);
        
    } else {
        // Run single performance test
        printf("=== SINGLE PERFORMANCE TEST ===\n");
        printf("Configuration:\n");
        printf("  Graph file: %s\n", strlen(graph_file) > 0 ? graph_file : "sample graph");
        printf("  Queries: %d\n", num_queries);
        printf("  Runs: %d\n", num_runs);
        printf("  Output: %s\n", output_file);
        printf("  Verbose: %s\n", verbose ? "Yes" : "No");
        printf("================================\n\n");
        
        // Load graph
        Graph* graph = NULL;
        if (strlen(graph_file) > 0) {
            printf("Loading graph from: %s\n", graph_file);
            graph = load_dimacs_graph(graph_file);
        }
        
        if (graph == NULL) {
            printf("Using sample graph for testing...\n");
            graph = create_sample_graph();
            if (graph == NULL) {
                fprintf(stderr, "Error: Failed to create any graph\n");
                return 1;
            }
        }
        
        printf("\n");
        print_graph_stats(graph);
        
        // Validate configuration
        if (num_queries < 100) {
            printf("Warning: Query count %d is quite small. Consider using -q 1000 or more.\n", num_queries);
        }
        if (num_queries < 1000) {
            printf("Note: Project requires ≥1000 queries for full evaluation.\n");
        }
        
        // Set up test configuration
        TestConfig config = {
            .num_runs = num_runs,
            .num_queries = num_queries,
            .verbose = verbose,
            .save_to_csv = true
        };
        strcpy(config.output_filename, output_file);
        
        // Run performance tests
        printf("\n🚀 Starting performance tests...\n");
        TestResults* results = run_performance_tests(graph, &config);
        
        if (results != NULL) {
            // Display results
            print_performance_results(results);
            print_comparison_table(results);
            
            // Generate analysis
            analyze_performance_results(results);
            generate_comparison_charts(results);
            print_heap_recommendations(results);
            
            // Cleanup
            free_test_results(results);
        } else {
            fprintf(stderr, "Error: Performance tests failed\n");
            free_graph(graph);
            return 1;
        }
        
        free_graph(graph);
    }
    
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║                     TESTING COMPLETED                     ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");
    
    printf("\nNext Steps:\n");
    printf("1. Download real DIMACS road network data from:\n");
    printf("   http://www.dis.uniroma1.it/challenge9/download.shtml\n");
    printf("2. Run with larger graphs: %s -f <graph.gr> -q 2000\n", argv[0]);
    printf("3. Generate plots from CSV results\n");
    printf("4. Complete project report with findings\n");
    
    return 0;
}
