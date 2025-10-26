#include "include/fib_heap.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int main() {
    printf("=== Simple Fibonacci Heap Test ===\n\n");
    
    printf("Test 1: Initialize heap with 3 vertices, source=0\n");
    fib_node** node_map = malloc(3 * sizeof(fib_node*));
    fib_node* heap = fib_init_dijkstra(3, 0, node_map);
    
    if (heap == NULL) {
        printf("FAILED: heap is NULL\n");
        return 1;
    }
    printf("PASSED: heap initialized\n\n");
    
    printf("Test 2: Extract first vertex (should be source with dist=0)\n");
    int v, d;
    heap = fib_extract_min(heap, &v, &d);
    printf("Extracted: vertex=%d, distance=%d\n", v, d);
    if (heap == NULL) {
        printf("ERROR: heap became NULL after first extract\n");
        return 1;
    }
    printf("Heap is not NULL, continuing...\n\n");
    
    printf("Test 3: Extract second vertex\n");
    heap = fib_extract_min(heap, &v, &d);
    printf("Extracted: vertex=%d, distance=%d\n", v, d);
    if (heap == NULL) {
        printf("ERROR: heap became NULL after second extract\n");
        return 1;
    }
    printf("Heap is not NULL, continuing...\n\n");
    
    printf("Test 4: Extract third vertex\n");
    heap = fib_extract_min(heap, &v, &d);
    printf("Extracted: vertex=%d, distance=%d\n", v, d);
    if (heap == NULL) {
        printf("SUCCESS: heap is NULL (as expected after extracting all nodes)\n");
    } else {
        printf("ERROR: heap should be NULL but it's not\n");
        return 1;
    }
    
    free(node_map);
    printf("\nAll tests passed!\n");
    return 0;
}
