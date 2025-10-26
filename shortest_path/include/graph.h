#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <stdbool.h>
#include "dijkstra.h"
#include "types.h"

// DIMACS graph loading 
Graph* load_dimacs_graph(const char* filename);  // Main function to load graph from file
void free_graph(Graph* graph);                   // Clean up graph memory

// Query generation 
QuerySet* generate_query_pairs(Graph* graph, int num_queries);  // Create random test queries
void free_query_set(QuerySet* queries);                         // Clean up query set

// Additional utility functions
Graph* create_sample_graph();                                    // Create test graph when no data available
bool validate_graph_connectivity(Graph* graph);                 // Validate graph structure
void print_query_sample(QuerySet* queries, int max_print);      // Print sample queries for debugging

// Graph statistics and information
void print_graph_stats(Graph* graph);           // Print nodes, edges, density etc.
int get_graph_num_nodes(Graph* graph);          // Get total vertices count
int get_graph_num_edges(Graph* graph);          // Get total edges count

// Internal file parsing helpers
bool parse_dimacs_header(FILE* file, int* num_nodes, int* num_edges);  // Read 'p' line from DIMACS
bool parse_dimacs_arc(FILE* file, int* from, int* to, double* weight); // Read 'a' lines (edges)

#endif
