#include "include/fib_heap.h"
#include "include/dijkstra.h"
#include "include/graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

void test_basic_operations() {
    printf("=== Test 1: Basic Node Creation ===\n");
    fib_node* node = fib_create_node(5, 0);
    if (node == NULL) {
        printf("FAILED: fib_create_node returned NULL\n");
        return;
    }
    printf("PASSED: Node created\n");
    
    printf("\n=== Test 2: Find Min on Single Node ===\n");
    fib_node* min = fib_find_min(node);
    if (min == NULL) {
        printf("FAILED: fib_find_min failed\n");
        return;
    }
    printf("PASSED: Found min\n");
    
    printf("\n=== Test 3: Insert Another Node ===\n");
    fib_node* heap = fib_insert(node, 3, 1);
    if (heap == NULL) {
        printf("FAILED: fib_insert returned NULL\n");
        return;
    }
    printf("PASSED: Inserted node with key=3, vertex=1\n");
    
    printf("\n=== Test 4: Find Min on Two Nodes ===\n");
    min = fib_find_min(heap);
    if (min == NULL) {
        printf("FAILED: fib_find_min returned NULL\n");
        return;
    }
    printf("PASSED: Found min\n");
    
    printf("\n=== Test 5: Extract Min ===\n");
    int vertex, key;
    heap = fib_extract_min(heap, &vertex, &key);
    if (key != 3 || vertex != 1) {
        printf("FAILED: Expected key=3, vertex=1, got key=%d, vertex=%d\n", key, vertex);
        return;
    }
    printf("PASSED: Extracted min with key=%d, vertex=%d\n", key, vertex);
    
    printf("\n=== Test 6: Extract Second Node ===\n");
    heap = fib_extract_min(heap, &vertex, &key);
    if (key != 5 || vertex != 0) {
        printf("FAILED: Expected key=5, vertex=0, got key=%d, vertex=%d\n", key, vertex);
        return;
    }
    printf("PASSED: Extracted second node with key=%d, vertex=%d\n", key, vertex);
    
    printf("\n=== Test 7: Heap Should Be Empty ===\n");
    if (!fib_is_empty(heap)) {
        printf("FAILED: Heap should be empty\n");
        return;
    }
    printf("PASSED: Heap is empty\n");
}

void test_dijkstra_init() {
    printf("\n\n=== Test 8: Dijkstra Initialization ===\n");
    int num_vertices = 5;
    int source = 0;
    
    fib_node** node_map = malloc(num_vertices * sizeof(fib_node*));
    if (node_map == NULL) {
        printf("FAILED: Could not allocate node_map\n");
        return;
    }
    
    fib_node* heap = fib_init_dijkstra(num_vertices, source, node_map);
    if (heap == NULL) {
        printf("FAILED: fib_init_dijkstra returned NULL\n");
        free(node_map);
        return;
    }
    printf("PASSED: Initialized heap with %d vertices\n", num_vertices);
    
    printf("\n=== Test 9: Check Source Distance ===\n");
    int v, d;
    heap = fib_extract_min(heap, &v, &d);
    
    if (v != source || d != 0) {
        printf("FAILED: Expected source vertex %d with key=0, got vertex=%d, key=%d\n", 
               source, v, d);
        fib_destroy(heap);
        free(node_map);
        return;
    }
    printf("PASSED: Source vertex %d has distance 0\n", source);
    
    printf("\n=== Test 10: Extract Remaining Vertices ===\n");
    int count = 1; // Already extracted source
    while (!fib_is_empty(heap)) {
        heap = fib_extract_min(heap, &v, &d);
        printf("  Extracted vertex=%d, distance=%d", v, d);
        if (heap == NULL) {
            printf(" (heap is now NULL)\n");
        } else {
            printf(" (heap is not NULL)\n");
        }
        count++;
        if (count > num_vertices) {
            printf("FAILED: Extracted more vertices than expected\n");
            break;
        }
    }
    
    if (count == num_vertices) {
        printf("PASSED: Extracted all %d vertices\n", num_vertices);
    } else {
        printf("FAILED: Expected %d vertices, got %d\n", num_vertices, count);
    }
    
    free(node_map);
}

void test_decrease_key() {
    printf("\n\n=== Test 11: Decrease Key Operation ===\n");
    
    fib_node** node_map = malloc(3 * sizeof(fib_node*));
    fib_node* heap = NULL;
    
    // Create heap with 3 nodes
    node_map[0] = fib_create_node(10, 0);
    node_map[1] = fib_create_node(20, 1);
    node_map[2] = fib_create_node(15, 2);
    
    heap = fib_combine(heap, node_map[0]);
    heap = fib_combine(heap, node_map[1]);
    heap = fib_combine(heap, node_map[2]);
    
    printf("Created heap with keys: 10, 20, 15\n");
    
    int v, k;
    heap = fib_extract_min(heap, &v, &k);
    if (k != 10 || v != 0) {
        printf("FAILED: Initial min should be vertex=0, key=10, got vertex=%d, key=%d\n", v, k);
        fib_destroy(heap);
        free(node_map);
        return;
    }
    printf("PASSED: Initial min is vertex=%d, key=%d\n", v, k);
    
    // Re-add the minimum and decrease key of vertex 1 from 20 to 5
    node_map[0] = fib_create_node(10, 0);
    heap = fib_combine(heap, node_map[0]);
    
    printf("\nDecreasing key of vertex 1 from 20 to 5...\n");
    heap = fib_decrease_key(heap, node_map[1], 5);
    
    heap = fib_extract_min(heap, &v, &k);
    if (k != 5 || v != 1) {
        printf("FAILED: After decrease_key, min should be vertex=1, key=5, got vertex=%d, key=%d\n", v, k);
        fib_destroy(heap);
        free(node_map);
        return;
    }
    printf("PASSED: After decrease_key, min is vertex=%d, key=%d\n", v, k);
    
    // Cleanup
    fib_destroy(heap);
    free(node_map);
    printf("PASSED: Decrease key test completed\n");
}

void test_small_graph() {
    printf("\n\n=== Test 12: Small Graph Dijkstra ===\n");
    
    // Create a simple graph: 0 -> 1 (weight 4), 0 -> 2 (weight 2), 2 -> 1 (weight 1)
    graph_t* g = graph_create(3);
    graph_add_edge(g, 0, 1, 4);
    graph_add_edge(g, 0, 2, 2);
    graph_add_edge(g, 2, 1, 1);
    
    printf("Created graph: 3 vertices, 3 edges\n");
    printf("  0 -> 1 (weight 4)\n");
    printf("  0 -> 2 (weight 2)\n");
    printf("  2 -> 1 (weight 1)\n");
    
    printf("\nRunning Dijkstra from vertex 0...\n");
    dijkstra_result_t* result = dijkstra_run(g, 0, HEAP_TYPE_FIBONACCI);
    
    if (result == NULL) {
        printf("FAILED: dijkstra_run returned NULL\n");
        graph_free(g);
        return;
    }
    
    printf("Expected distances: [0, 3, 2]\n");
    printf("Actual distances:   [%d, %d, %d]\n", 
           result->distances[0], result->distances[1], result->distances[2]);
    
    if (result->distances[0] == 0 && 
        result->distances[1] == 3 && 
        result->distances[2] == 2) {
        printf("PASSED: All distances correct\n");
    } else {
        printf("FAILED: Distances incorrect\n");
    }
    
    dijkstra_result_free(result);
    graph_free(g);
}

int main() {
    printf("╔══════════════════════════════════════════════════════════╗\n");
    printf("║      FIBONACCI HEAP DETAILED DEBUGGING TESTS             ║\n");
    printf("╚══════════════════════════════════════════════════════════╝\n\n");
    
    test_basic_operations();
    test_dijkstra_init();
    test_decrease_key();
    test_small_graph();
    
    printf("\n\n╔══════════════════════════════════════════════════════════╗\n");
    printf("║                  ALL TESTS COMPLETED                     ║\n");
    printf("╚══════════════════════════════════════════════════════════╝\n");
    
    return 0;
}
