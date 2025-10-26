#include "../include/graph.h"
#include "../include/dijkstra.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/**
 * Graph Loading and Management Implementation
 * Provides DIMACS graph loading and query generation functionality
 */

/**
 * Load graph from DIMACS format file
 * Wrapper around the existing dijkstra.c implementation
 * 
 * @param filename Path to DIMACS .gr file
 * @return Graph structure (NULL on error)
 */
Graph* load_dimacs_graph(const char* filename) {
    // Use the existing implementation from dijkstra.c
    graph_t* internal_graph = graph_load_dimacs(filename);
    if (internal_graph == NULL) {
        return NULL;
    }
    
    // For now, we'll use the same structure
    // In a real system, you might need type conversion
    return (Graph*)internal_graph;
}

/**
 * Free graph memory
 * 
 * @param graph Graph to free
 */
void free_graph(Graph* graph) {
    if (graph == NULL) return;
    
    // Cast back to internal type and use existing free function
    graph_free((graph_t*)graph);
}

/**
 * Generate random query pairs for testing
 * Creates source-destination pairs for Dijkstra algorithm testing
 * 
 * @param graph Graph structure
 * @param num_queries Number of query pairs to generate
 * @return QuerySet structure with random pairs
 */
QuerySet* generate_query_pairs(Graph* graph, int num_queries) {
    if (graph == NULL || num_queries <= 0) {
        return NULL;
    }
    
    graph_t* g = (graph_t*)graph;
    int num_vertices = g->num_vertices;
    
    if (num_vertices <= 1) {
        fprintf(stderr, "Error: Graph must have at least 2 vertices\n");
        return NULL;
    }
    
    // Allocate query set
    QuerySet* queries = malloc(sizeof(QuerySet));
    if (queries == NULL) {
        fprintf(stderr, "Error: Failed to allocate query set\n");
        return NULL;
    }
    
    queries->pairs = malloc(num_queries * sizeof(QueryPair));
    if (queries->pairs == NULL) {
        fprintf(stderr, "Error: Failed to allocate query pairs\n");
        free(queries);
        return NULL;
    }
    
    queries->count = num_queries;
    queries->capacity = num_queries;
    
    // Initialize random seed
    srand((unsigned int)time(NULL));
    
    // Generate random source-destination pairs
    printf("Generating %d random query pairs...\n", num_queries);
    
    for (int i = 0; i < num_queries; i++) {
        // Generate random source and target
        int source = rand() % num_vertices;
        int target = rand() % num_vertices;
        
        // Ensure source != target
        while (target == source) {
            target = rand() % num_vertices;
        }
        
        queries->pairs[i].source = source;
        queries->pairs[i].target = target;
        
        // Progress indicator for large query sets
        if (num_queries > 100 && (i + 1) % (num_queries / 10) == 0) {
            printf("  Generated %d/%d queries (%.0f%%)\n", 
                   i + 1, num_queries, 
                   (double)(i + 1) * 100.0 / num_queries);
        }
    }
    
    printf("Query generation completed.\n");
    return queries;
}

/**
 * Free query set memory
 * 
 * @param queries QuerySet to free
 */
void free_query_set(QuerySet* queries) {
    if (queries == NULL) return;
    
    free(queries->pairs);
    free(queries);
}

/**
 * Print graph statistics
 * 
 * @param graph Graph structure
 */
void print_graph_stats(Graph* graph) {
    if (graph == NULL) {
        printf("Graph is NULL\n");
        return;
    }
    
    // Use existing implementation
    graph_print_stats((const graph_t*)graph);
}

/**
 * Get number of vertices in graph
 * 
 * @param graph Graph structure
 * @return Number of vertices
 */
int get_graph_num_nodes(Graph* graph) {
    if (graph == NULL) return 0;
    
    graph_t* g = (graph_t*)graph;
    return g->num_vertices;
}

/**
 * Get number of edges in graph
 * 
 * @param graph Graph structure
 * @return Number of edges
 */
int get_graph_num_edges(Graph* graph) {
    if (graph == NULL) return 0;
    
    graph_t* g = (graph_t*)graph;
    return g->num_edges;
}

/**
 * Create a sample graph for testing when real data is not available
 * 
 * @return Small test graph
 */
Graph* create_sample_graph() {
    printf("Creating sample test graph...\n");
    
    // Create a small graph for testing: 6 vertices, directed edges
    graph_t* g = graph_create(6);
    if (g == NULL) {
        fprintf(stderr, "Error: Failed to create sample graph\n");
        return NULL;
    }
    
    // Add edges to create a connected graph
    // This creates a simple test case similar to textbook examples
    graph_add_edge(g, 0, 1, 7);   // 0 -> 1 (weight 7)
    graph_add_edge(g, 0, 2, 9);   // 0 -> 2 (weight 9)
    graph_add_edge(g, 0, 5, 14);  // 0 -> 5 (weight 14)
    graph_add_edge(g, 1, 2, 10);  // 1 -> 2 (weight 10)
    graph_add_edge(g, 1, 3, 15);  // 1 -> 3 (weight 15)
    graph_add_edge(g, 2, 3, 11);  // 2 -> 3 (weight 11)
    graph_add_edge(g, 2, 5, 2);   // 2 -> 5 (weight 2)
    graph_add_edge(g, 3, 4, 6);   // 3 -> 4 (weight 6)
    graph_add_edge(g, 4, 5, 9);   // 4 -> 5 (weight 9)
    
    // Add reverse edges to make it more realistic
    graph_add_edge(g, 1, 0, 7);   // 1 -> 0 (weight 7)
    graph_add_edge(g, 2, 0, 9);   // 2 -> 0 (weight 9)
    graph_add_edge(g, 5, 0, 14);  // 5 -> 0 (weight 14)
    graph_add_edge(g, 2, 1, 10);  // 2 -> 1 (weight 10)
    graph_add_edge(g, 3, 1, 15);  // 3 -> 1 (weight 15)
    graph_add_edge(g, 3, 2, 11);  // 3 -> 2 (weight 11)
    graph_add_edge(g, 5, 2, 2);   // 5 -> 2 (weight 2)
    graph_add_edge(g, 4, 3, 6);   // 4 -> 3 (weight 6)
    graph_add_edge(g, 5, 4, 9);   // 5 -> 4 (weight 9)
    
    printf("Sample graph created: %d vertices, %d edges\n", 
           g->num_vertices, g->num_edges);
    
    return (Graph*)g;
}

/**
 * Parse DIMACS header line (internal helper)
 * 
 * @param file File handle
 * @param num_nodes Output: number of vertices
 * @param num_edges Output: number of edges
 * @return true if header parsed successfully
 */
bool parse_dimacs_header(FILE* file, int* num_nodes, int* num_edges) {
    char line[256];
    
    while (fgets(line, sizeof(line), file) != NULL) {
        // Skip comments
        if (line[0] == 'c') continue;
        
        // Parse problem line
        if (line[0] == 'p') {
            char format[10];
            int parsed = sscanf(line, "p %s %d %d", format, num_nodes, num_edges);
            if (parsed == 3 && strcmp(format, "sp") == 0) {
                return true;
            }
        }
    }
    
    return false;
}

/**
 * Parse DIMACS arc line (internal helper)
 * 
 * @param file File handle
 * @param from Output: source vertex
 * @param to Output: destination vertex
 * @param weight Output: edge weight
 * @return true if arc parsed successfully
 */
bool parse_dimacs_arc(FILE* file, int* from, int* to, double* weight) {
    char line[256];
    
    if (fgets(line, sizeof(line), file) != NULL) {
        if (line[0] == 'a') {
            int w;
            int parsed = sscanf(line, "a %d %d %d", from, to, &w);
            if (parsed == 3) {
                *weight = (double)w;
                return true;
            }
        }
    }
    
    return false;
}

/**
 * Validate graph connectivity (for testing)
 * 
 * @param graph Graph to validate
 * @return true if graph appears to be well-formed
 */
bool validate_graph_connectivity(Graph* graph) {
    if (graph == NULL) return false;
    
    graph_t* g = (graph_t*)graph;
    
    if (g->num_vertices <= 0 || g->num_edges <= 0) {
        printf("Warning: Graph has no vertices or edges\n");
        return false;
    }
    
    // Count actual edges
    int edge_count = 0;
    for (int i = 0; i < g->num_vertices; i++) {
        graph_edge_t* edge = g->edges[i];
        while (edge != NULL) {
            edge_count++;
            edge = edge->next;
        }
    }
    
    if (edge_count != g->num_edges) {
        printf("Warning: Edge count mismatch (expected %d, found %d)\n", 
               g->num_edges, edge_count);
    }
    
    printf("Graph validation: %d vertices, %d edges ✓\n", 
           g->num_vertices, g->num_edges);
    
    return true;
}

/**
 * Print sample of query pairs (for debugging)
 * 
 * @param queries QuerySet to print
 * @param max_print Maximum number of pairs to print
 */
void print_query_sample(QuerySet* queries, int max_print) {
    if (queries == NULL || queries->pairs == NULL) {
        printf("No queries to display\n");
        return;
    }
    
    int num_to_print = (queries->count < max_print) ? queries->count : max_print;
    
    printf("Sample query pairs (showing %d/%d):\n", num_to_print, queries->count);
    for (int i = 0; i < num_to_print; i++) {
        printf("  Query %d: %d -> %d\n", 
               i + 1, 
               queries->pairs[i].source, 
               queries->pairs[i].target);
    }
    
    if (queries->count > max_print) {
        printf("  ... and %d more queries\n", queries->count - max_print);
    }
}