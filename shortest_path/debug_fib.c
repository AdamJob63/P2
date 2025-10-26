#include "include/fib_heap.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int main() {
    printf("DEBUG: Testing single node creation...\n");
    
    fib_node* node = fib_create_node(0, 0);
    if (node == NULL) {
        printf("ERROR: fib_create_node returned NULL\n");
        return 1;
    }
    printf("DEBUG: Node created successfully\n");
    
    printf("DEBUG: Testing fib_find_min on single node...\n");
    fib_node* min = fib_find_min(node);
    if (min == NULL) {
        printf("ERROR: fib_find_min returned NULL\n");
        return 1;
    }
    printf("DEBUG: Single node find_min worked\n");
    
    printf("DEBUG: Testing two node initialization...\n");
    fib_node** node_map = malloc(2 * sizeof(fib_node*));
    fib_node* heap = fib_init_dijkstra(2, 0, node_map);
    
    if (heap == NULL) {
        printf("ERROR: fib_init_dijkstra returned NULL\n");
        return 1;
    }
    
    printf("DEBUG: Two-node heap initialized, testing find_min...\n");
    min = fib_find_min(heap);
    if (min == NULL) {
        printf("ERROR: fib_find_min on two-node heap returned NULL\n");
        return 1;
    }
    printf("DEBUG: Two-node find_min worked\n");
    
    // Clean up
    fib_destroy(heap);
    free(node_map);
    free(node);
    
    return 0;
}