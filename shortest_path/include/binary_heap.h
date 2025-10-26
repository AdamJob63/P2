#ifndef BINARY_HEAP_H
#define BINARY_HEAP_H

#include <stddef.h>
#include <stdbool.h>
#include "heap_interface.h"

typedef struct BinaryHeapNode {
    int vertex;
    double distance;
} BinaryHeapNode;

typedef struct {
    BinaryHeapNode* nodes;
    size_t capacity;
    size_t size;
    int* positions; // Maps vertex to position in heap for decrease-key
} BinaryHeap;

// Binary Heap interface
HeapInterface get_binary_heap_interface();

// Interface adapter function
HeapNode* binary_heap_pop_interface(Heap* heap);

// Specific binary heap functions 
BinaryHeap* binary_heap_create();   //constructor
void binary_heap_push(BinaryHeap* heap, int vertex, double distance);   //insert new element
BinaryHeapNode binary_heap_pop(BinaryHeap* heap);   //remove and return min element
bool binary_heap_empty(BinaryHeap* heap);    //check if heap is empty
size_t binary_heap_size(BinaryHeap* heap);    //get current element count
void binary_heap_decrease_key(BinaryHeap* heap, int vertex, double new_distance);   //update existing element's key
void binary_heap_destroy(BinaryHeap* heap);    //destructor

#endif 
