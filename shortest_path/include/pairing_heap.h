#ifndef PAIRING_HEAP_H
#define PAIRING_HEAP_H

#include <stddef.h>
#include <stdbool.h>
#include "heap_interface.h"

#define MAX_NODES 1000000

typedef struct PairingHeapNode {
    int vertex;
    double distance;
    struct PairingHeapNode* child;
    struct PairingHeapNode* sibling;
    struct PairingHeapNode* prev; // for decrease-key support
} PairingHeapNode;

typedef struct {
    PairingHeapNode* root;
    size_t size;
    PairingHeapNode** nodes; // For decrease-key operations
} PairingHeap;

// Pairing Heap interface
HeapInterface get_pairing_heap_interface();

// Specific pairing heap functions
PairingHeap* pairing_heap_create();    //constructor
void pairing_heap_push(PairingHeap* heap, int vertex, double distance);   //insert element
PairingHeapNode* pairing_heap_pop(PairingHeap* heap);   //remove min element
bool pairing_heap_empty(PairingHeap* heap);   //check if heap is empty
size_t pairing_heap_size(PairingHeap* heap);  //get size
void pairing_heap_decrease_key(PairingHeap* heap, int vertex, double new_distance);   //update key
void pairing_heap_destroy(PairingHeap* heap);  //destructor

// Internal helper functions
PairingHeapNode* pairing_heap_merge(PairingHeapNode* a, PairingHeapNode* b);     //merge two heaps
PairingHeapNode* pairing_heap_merge_pairs(PairingHeapNode* first);     //merge list of the heaps

#endif
