#ifndef COMPARISON_H
#define COMPARISON_H

#include "test_harness.h"
#include "types.h"

// Analysis functions 
void analyze_performance_results(TestResults* results);        // Analyze test results and compute comparative metrics
void generate_comparison_charts(TestResults* results);         // Create visual comparison charts and graphs
void print_heap_recommendations(TestResults* results);         // Print practical usage recommendations based on data

#endif
