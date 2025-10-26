#ifndef HEAP_INTERFACE_H
#define HEAP_INTERFACE_H

#include <stddef.h>
#include <stdbool.h>

typedef struct HeapNode {
    int vertex;  
    double distance;  
    struct HeapNode* left;
    struct HeapNode* right;
    struct HeapNode* child;
    struct HeapNode* parent;   
    bool mark;    
    int degree;   
} HeapNode;

typedef struct {
    HeapNode* min;   
    int size;        
    HeapNode** nodes; // For decrease-key operations
} Heap;

// Heap interface functions
typedef struct {
    Heap* (*create)();  //constructor
    void (*push)(Heap* heap, int vertex, double distance);   //insert element
    HeapNode* (*pop)(Heap* heap);   //remove and return min element
    bool (*empty)(Heap* heap);    //check if heap is empty
    size_t (*size)(Heap* heap);      //get number of elements
    void (*decrease_key)(Heap* heap, int vertex, double new_distance);  //update key
    void (*destroy)(Heap* heap);   //destructor
} HeapInterface;

#endif
