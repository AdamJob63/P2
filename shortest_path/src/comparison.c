#include "../include/comparison.h"
#include "../include/test_harness.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/**
 * Heap Comparison and Analysis Implementation
 * Provides detailed analysis of heap performance characteristics
 */

/**
 * Analyze performance results and compute comparative metrics
 * 
 * @param results Test results from performance testing
 */
void analyze_performance_results(TestResults* results) {
    if (results == NULL || results->count < 2) {
        printf("Insufficient data for performance analysis\n");
        return;
    }
    
    printf("\n=== PERFORMANCE ANALYSIS ===\n");
    
    // Find best and worst performing heaps
    int fastest_heap = 0;
    int slowest_heap = 0;
    double min_time = results->results[0].stats.avg_runtime_ms;
    double max_time = results->results[0].stats.avg_runtime_ms;
    
    for (int i = 1; i < results->count; i++) {
        double time = results->results[i].stats.avg_runtime_ms;
        if (time < min_time) {
            min_time = time;
            fastest_heap = i;
        }
        if (time > max_time) {
            max_time = time;
            slowest_heap = i;
        }
    }
    
    printf("Fastest: %s (%.2f ms average)\n", 
           results->results[fastest_heap].heap_name, min_time);
    printf("Slowest: %s (%.2f ms average)\n", 
           results->results[slowest_heap].heap_name, max_time);
    printf("Performance gap: %.2fx speedup\n", max_time / min_time);
    
    // Calculate and display relative performance
    printf("\nRelative Performance (vs %s):\n", 
           results->results[0].heap_name);  // Use first heap as baseline
    
    double baseline = results->results[0].stats.avg_runtime_ms;
    
    for (int i = 0; i < results->count; i++) {
        double time = results->results[i].stats.avg_runtime_ms;
        double speedup = baseline / time;
        double efficiency = (baseline - time) / baseline * 100.0;
        
        printf("  %s: %.2fx", results->results[i].heap_name, speedup);
        if (speedup > 1.0) {
            printf(" (%.1f%% faster)", efficiency);
        } else if (speedup < 1.0) {
            printf(" (%.1f%% slower)", -efficiency);
        } else {
            printf(" (same performance)");
        }
        printf("\n");
    }
    
    // Consistency analysis
    printf("\nConsistency Analysis (Standard Deviation):\n");
    for (int i = 0; i < results->count; i++) {
        PerformanceStats* stats = &results->results[i].stats;
        double cv = stats->std_dev_ms / stats->avg_runtime_ms * 100.0;  // Coefficient of variation
        
        printf("  %s: σ=%.2f ms (CV=%.1f%%)", 
               results->results[i].heap_name, stats->std_dev_ms, cv);
        
        if (cv < 5.0) {
            printf(" - Very consistent");
        } else if (cv < 15.0) {
            printf(" - Moderately consistent");
        } else {
            printf(" - High variability");
        }
        printf("\n");
    }
    
    // Statistical significance (simplified)
    printf("\nStatistical Confidence:\n");
    for (int i = 0; i < results->count; i++) {
        PerformanceStats* stats = &results->results[i].stats;
        double margin_of_error = 1.96 * (stats->std_dev_ms / sqrt(stats->num_runs));  // 95% CI
        
        printf("  %s: %.2f ms ± %.2f ms (95%% CI)\n",
               results->results[i].heap_name,
               stats->avg_runtime_ms,
               margin_of_error);
    }
    
    printf("============================\n");
}

/**
 * Generate visual comparison charts (text-based)
 * 
 * @param results Test results from performance testing
 */
void generate_comparison_charts(TestResults* results) {
    if (results == NULL || results->count == 0) {
        printf("No data for chart generation\n");
        return;
    }
    
    printf("\n=== PERFORMANCE COMPARISON CHART ===\n");
    
    // Find max time for scaling
    double max_time = 0.0;
    for (int i = 0; i < results->count; i++) {
        if (results->results[i].stats.avg_runtime_ms > max_time) {
            max_time = results->results[i].stats.avg_runtime_ms;
        }
    }
    
    // Text-based horizontal bar chart
    printf("Average Runtime (ms):\n");
    printf("0");
    for (int i = 1; i <= 10; i++) {
        printf("%8.0f", (max_time * i) / 10);
    }
    printf("\n");
    
    for (int i = 0; i < results->count; i++) {
        PerformanceStats* stats = &results->results[i].stats;
        int bar_length = (int)((stats->avg_runtime_ms / max_time) * 50);
        
        printf("%-12s |", results->results[i].heap_name);
        for (int j = 0; j < bar_length; j++) {
            printf("█");
        }
        printf(" %.2f ms\n", stats->avg_runtime_ms);
    }
    
    // Throughput chart
    printf("\nThroughput (queries/second):\n");
    double max_throughput = 0.0;
    for (int i = 0; i < results->count; i++) {
        PerformanceStats* stats = &results->results[i].stats;
        double throughput = (stats->num_queries * 1000.0) / stats->avg_runtime_ms;
        if (throughput > max_throughput) {
            max_throughput = throughput;
        }
    }
    
    for (int i = 0; i < results->count; i++) {
        PerformanceStats* stats = &results->results[i].stats;
        double throughput = (stats->num_queries * 1000.0) / stats->avg_runtime_ms;
        int bar_length = (int)((throughput / max_throughput) * 50);
        
        printf("%-12s |", results->results[i].heap_name);
        for (int j = 0; j < bar_length; j++) {
            printf("█");
        }
        printf(" %.1f q/s\n", throughput);
    }
    
    printf("====================================\n");
}

/**
 * Print practical usage recommendations
 * 
 * @param results Test results from performance testing
 */
void print_heap_recommendations(TestResults* results) {
    if (results == NULL || results->count == 0) {
        printf("No data for recommendations\n");
        return;
    }
    
    printf("\n=== HEAP SELECTION RECOMMENDATIONS ===\n");
    
    // Analyze results and provide recommendations
    HeapComparison comparisons[3] = {0};  // Support up to 3 heaps
    int num_comparisons = (results->count < 3) ? results->count : 3;
    
    // Calculate comparison metrics
    double baseline_time = results->results[0].stats.avg_runtime_ms;  // Use first as baseline
    
    for (int i = 0; i < num_comparisons; i++) {
        PerformanceStats* stats = &results->results[i].stats;
        
        strcpy(comparisons[i].heap_name, results->results[i].heap_name);
        comparisons[i].speedup_factor = baseline_time / stats->avg_runtime_ms;
        comparisons[i].memory_efficiency = 1.0;  // Placeholder - would need actual memory measurements
        
        // Determine characteristics based on heap type
        if (strstr(results->results[i].heap_name, "Binary") != NULL) {
            comparisons[i].supports_decrease_key = true;
            comparisons[i].best_use_case = "Dense graphs, simple implementation";
        } else if (strstr(results->results[i].heap_name, "Pairing") != NULL) {
            comparisons[i].supports_decrease_key = true;
            comparisons[i].best_use_case = "Good all-around performance, moderate complexity";
        } else if (strstr(results->results[i].heap_name, "Fibonacci") != NULL) {
            comparisons[i].supports_decrease_key = true;
            comparisons[i].best_use_case = "Sparse graphs, many decrease-key operations";
        } else {
            comparisons[i].supports_decrease_key = false;
            comparisons[i].best_use_case = "Unknown";
        }
    }
    
    // Print detailed recommendations
    printf("\nDetailed Analysis:\n");
    for (int i = 0; i < num_comparisons; i++) {
        printf("\n%s:\n", comparisons[i].heap_name);
        printf("  Performance: %.2fx relative to baseline\n", comparisons[i].speedup_factor);
        printf("  Decrease-Key: %s\n", comparisons[i].supports_decrease_key ? "Efficient" : "Not supported");
        printf("  Best for: %s\n", comparisons[i].best_use_case);
        
        // Performance rating
        if (comparisons[i].speedup_factor >= 1.2) {
            printf("  Rating: ⭐⭐⭐ Excellent performance\n");
        } else if (comparisons[i].speedup_factor >= 1.0) {
            printf("  Rating: ⭐⭐ Good performance\n");
        } else if (comparisons[i].speedup_factor >= 0.8) {
            printf("  Rating: ⭐ Acceptable performance\n");
        } else {
            printf("  Rating: ⚠️ Below-average performance\n");
        }
    }
    
    // Overall recommendations
    printf("\nGeneral Recommendations:\n");
    
    // Find best performer
    int best_heap = 0;
    for (int i = 1; i < num_comparisons; i++) {
        if (comparisons[i].speedup_factor > comparisons[best_heap].speedup_factor) {
            best_heap = i;
        }
    }
    
    printf("\n🏆 Winner: %s\n", comparisons[best_heap].heap_name);
    printf("   %.2fx faster than baseline\n", comparisons[best_heap].speedup_factor);
    printf("   %s\n", comparisons[best_heap].best_use_case);
    
    printf("\nChoice Guidelines:\n");
    printf("• Small graphs (<1000 vertices): Any heap will work, choose simplest\n");
    printf("• Medium graphs (1K-100K vertices): Consider all options based on density\n");
    printf("• Large graphs (>100K vertices): Advanced heaps (Fibonacci/Pairing) recommended\n");
    printf("• Many decrease-key ops: Fibonacci or Pairing heap\n");
    printf("• Memory constraints: Binary heap (simplest structure)\n");
    printf("• Implementation time: Binary heap (easiest to implement and debug)\n");
    
    printf("\nImplementation Complexity:\n");
    printf("  Binary Heap:    ⭐ Simple (recommended for learning)\n");
    printf("  Pairing Heap:   ⭐⭐ Moderate (good performance-complexity tradeoff)\n");
    printf("  Fibonacci Heap: ⭐⭐⭐ Complex (best theoretical performance)\n");
    
    printf("=======================================\n");
    
    // Export recommendations to file (placeholder)
    printf("\nNote: For detailed analysis, export results to CSV and create plots\n");
    printf("Recommended plots:\n");
    printf("- Runtime vs Graph Size\n"); 
    printf("- Throughput comparison\n");
    printf("- Memory usage comparison\n");
    printf("- Scalability analysis\n");
}