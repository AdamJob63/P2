#include "../include/dijkstra.h"
#include "fib_heap.h"
#include "../include/binary_heap.h"
#include "../include/pairing_heap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <limits.h>

/**
 * Unified Dijkstra Algorithm Implementation
 * Supports multiple heap types: Fibonacci, Binary, and Pairing heaps
 */

/**
 * Dijkstra implementation using Fibonacci Heap
 */
dijkstra_result_t* dijkstra_run_fibonacci(graph_t* g, int source) {
    int n = g->num_vertices;
    
    // Initialize data structures
    int* distances = malloc(n * sizeof(int));
    int* predecessors = malloc(n * sizeof(int));
    fib_node** node_map = malloc(n * sizeof(fib_node*));
    
    for (int v = 0; v < n; v++) {
        distances[v] = (v == source) ? 0 : INT_MAX;
        predecessors[v] = -1;
    }
    
    // Create heap with all vertices
    fib_node* heap = fib_init_dijkstra(n, source, node_map);
    
    long long ops = 0;
    
    while (!fib_is_empty(heap)) {
        int u, dist_u;
        heap = fib_extract_min(heap, &u, &dist_u);
        ops++;
        
        if (u == -1) break;
        if (dist_u > distances[u]) continue;
        
        // Relax edges
        for (graph_edge_t* e = g->edges[u]; e != NULL; e = e->next) {
            int v = e->to;
            int weight = e->weight;
            
            if (distances[u] == INT_MAX) continue;
            
            int new_dist = distances[u] + weight;
            if (new_dist < distances[v]) {
                distances[v] = new_dist;
                predecessors[v] = u;
                heap = fib_decrease_key(heap, node_map[v], new_dist);
                ops++;
            }
        }
    }
    
    // Build result
    dijkstra_result_t* res = malloc(sizeof(dijkstra_result_t));
    res->heap_type = HEAP_TYPE_FIBONACCI;
    res->source = source;
    res->num_vertices = n;
    res->distances = distances;
    res->predecessors = predecessors;
    res->num_operations = ops;
    
    fib_destroy(heap);
    free(node_map);
    
    return res;
}

/**
 * Dijkstra implementation using Binary Heap
 */
dijkstra_result_t* dijkstra_run_binary(graph_t* g, int source) {
    int n = g->num_vertices;
    
    // Initialize data structures
    int* distances = malloc(n * sizeof(int));
    int* predecessors = malloc(n * sizeof(int));
    bool* visited = malloc(n * sizeof(bool));
    
    for (int v = 0; v < n; v++) {
        distances[v] = (v == source) ? 0 : INT_MAX;
        predecessors[v] = -1;
        visited[v] = false;
    }
    
    // Create binary heap
    BinaryHeap* heap = binary_heap_create();
    
    // Add source vertex
    binary_heap_push(heap, source, 0.0);
    
    long long ops = 0;
    
    while (!binary_heap_empty(heap)) {
        BinaryHeapNode min_node = binary_heap_pop(heap);
        ops++;
        
        int u = min_node.vertex;
        if (visited[u]) continue;
        visited[u] = true;
        
        // Relax edges
        for (graph_edge_t* e = g->edges[u]; e != NULL; e = e->next) {
            int v = e->to;
            int weight = e->weight;
            
            if (visited[v]) continue;
            if (distances[u] == INT_MAX) continue;
            
            int new_dist = distances[u] + weight;
            if (new_dist < distances[v]) {
                distances[v] = new_dist;
                predecessors[v] = u;
                
                // Add to heap or decrease key
                binary_heap_push(heap, v, (double)new_dist);
                ops++;
            }
        }
    }
    
    // Build result
    dijkstra_result_t* res = malloc(sizeof(dijkstra_result_t));
    res->heap_type = HEAP_TYPE_BINARY;
    res->source = source;
    res->num_vertices = n;
    res->distances = distances;
    res->predecessors = predecessors;
    res->num_operations = ops;
    
    binary_heap_destroy(heap);
    free(visited);
    
    return res;
}

/**
 * Dijkstra implementation using Pairing Heap
 */
dijkstra_result_t* dijkstra_run_pairing(graph_t* g, int source) {
    int n = g->num_vertices;
    
    // Initialize data structures
    int* distances = malloc(n * sizeof(int));
    int* predecessors = malloc(n * sizeof(int));
    bool* visited = malloc(n * sizeof(bool));
    
    for (int v = 0; v < n; v++) {
        distances[v] = (v == source) ? 0 : INT_MAX;
        predecessors[v] = -1;
        visited[v] = false;
    }
    
    // Create pairing heap
    PairingHeap* heap = pairing_heap_create();
    
    // Add source vertex
    pairing_heap_push(heap, source, 0.0);
    
    long long ops = 0;
    
    while (!pairing_heap_empty(heap)) {
        PairingHeapNode* min_node = pairing_heap_pop(heap);
        ops++;
        
        if (min_node == NULL) break;
        
        int u = min_node->vertex;
        free(min_node);  // Free the extracted node
        
        if (visited[u]) continue;
        visited[u] = true;
        
        // Relax edges
        for (graph_edge_t* e = g->edges[u]; e != NULL; e = e->next) {
            int v = e->to;
            int weight = e->weight;
            
            if (visited[v]) continue;
            if (distances[u] == INT_MAX) continue;
            
            int new_dist = distances[u] + weight;
            if (new_dist < distances[v]) {
                distances[v] = new_dist;
                predecessors[v] = u;
                
                // Add to heap or decrease key
                pairing_heap_push(heap, v, (double)new_dist);
                ops++;
            }
        }
    }
    
    // Build result
    dijkstra_result_t* res = malloc(sizeof(dijkstra_result_t));
    res->heap_type = HEAP_TYPE_PAIRING;
    res->source = source;
    res->num_vertices = n;
    res->distances = distances;
    res->predecessors = predecessors;
    res->num_operations = ops;
    
    pairing_heap_destroy(heap);
    free(visited);
    
    return res;
}

/**
 * Main Dijkstra function that dispatches to specific heap implementation
 */
dijkstra_result_t* dijkstra_run(graph_t* graph, int source, heap_type_t type) {
    if (graph == NULL || source < 0 || source >= graph->num_vertices) {
        return NULL;
    }
    
    clock_t start_time = clock();
    dijkstra_result_t* result;
    
    switch (type) {
        case HEAP_TYPE_FIBONACCI:
            result = dijkstra_run_fibonacci(graph, source);
            break;
            
        case HEAP_TYPE_BINARY:
            result = dijkstra_run_binary(graph, source);
            break;
            
        case HEAP_TYPE_PAIRING:
            result = dijkstra_run_pairing(graph, source);
            break;
            
        default:
            fprintf(stderr, "Error: Unknown heap type %d\n", type);
            return NULL;
    }
    
    if (result != NULL) {
        clock_t end_time = clock();
        result->time_ms = ((double)(end_time - start_time)) / CLOCKS_PER_SEC * 1000.0;
    }
    
    return result;
}

/**
 * Single target version of Dijkstra (early termination)
 */
dijkstra_result_t* dijkstra_run_single_target(graph_t* graph, int source, int target, heap_type_t heap_type) {
    // For now, just use the regular version
    // In an optimized implementation, we'd terminate early when target is reached
    return dijkstra_run(graph, source, heap_type);
}