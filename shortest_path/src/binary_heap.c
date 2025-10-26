#include "../include/binary_heap.h"
#include <stdlib.h>
#include <limits.h>

#define INITIAL_CAPACITY 1024
#define MAX_NODES 1000000  

BinaryHeap* binary_heap_create() {
    BinaryHeap* heap = malloc(sizeof(BinaryHeap));
    heap->capacity = INITIAL_CAPACITY;
    heap->size = 0;
    heap->nodes = malloc(INITIAL_CAPACITY * sizeof(BinaryHeapNode));
    heap->positions = malloc(MAX_NODES * sizeof(int));
    
    // Initialize positions to -1 (not in heap)
    for (int i = 0; i < MAX_NODES; i++) {
        heap->positions[i] = -1;
    }
    return heap;
}

void binary_heap_push(BinaryHeap* heap, int vertex, double distance) {
    // Resize if needed
    if (heap->size >= heap->capacity) {
        heap->capacity *= 2;
        heap->nodes = realloc(heap->nodes, heap->capacity * sizeof(BinaryHeapNode));
    }
    
    // Add new node at the end
    heap->nodes[heap->size].vertex = vertex;
    heap->nodes[heap->size].distance = distance;
    heap->positions[vertex] = heap->size;
    
    // Bubble up to maintain heap property
    int current = heap->size;
    while (current > 0) {
        int parent = (current - 1) / 2;
        if (heap->nodes[current].distance >= heap->nodes[parent].distance) break;
        
        // Swap with parent
        BinaryHeapNode temp = heap->nodes[current];
        heap->nodes[current] = heap->nodes[parent];
        heap->nodes[parent] = temp;
        
        // Update positions
        heap->positions[heap->nodes[current].vertex] = current;
        heap->positions[heap->nodes[parent].vertex] = parent;
        
        current = parent;
    }
    heap->size++;
}

BinaryHeapNode binary_heap_pop(BinaryHeap* heap) {
    if (heap->size == 0) {
        BinaryHeapNode empty = {-1, -1.0};
        return empty;
    }
    
    BinaryHeapNode min = heap->nodes[0];  // Store the min element
    heap->positions[min.vertex] = -1;     // Mark as removed
    
    // Move last element to root
    heap->size--;
    if (heap->size > 0) {
        heap->nodes[0] = heap->nodes[heap->size];
        heap->positions[heap->nodes[0].vertex] = 0;
        
        // Bubble down to maintain heap property
        int current = 0;
        while (1) {
            int left = 2 * current + 1;
            int right = 2 * current + 2;
            int smallest = current;
            
            if (left < heap->size && heap->nodes[left].distance < heap->nodes[smallest].distance) {
                smallest = left;
            }
            if (right < heap->size && heap->nodes[right].distance < heap->nodes[smallest].distance) {
                smallest = right;
            }
            if (smallest == current) break;
            
            // Swap with smallest child
            BinaryHeapNode temp = heap->nodes[current];
            heap->nodes[current] = heap->nodes[smallest];
            heap->nodes[smallest] = temp;
            
            // Update positions
            heap->positions[heap->nodes[current].vertex] = current;
            heap->positions[heap->nodes[smallest].vertex] = smallest;
            
            current = smallest;
        }
    }
    return min;
}

// Interface adapter function
HeapNode* binary_heap_pop_interface(Heap* heap) {
    BinaryHeap* bheap = (BinaryHeap*)heap;
    BinaryHeapNode result = binary_heap_pop(bheap);
    
    if (result.vertex == -1) return NULL;
    
    // Create a HeapNode to return
    HeapNode* node = malloc(sizeof(HeapNode));
    node->vertex = result.vertex;
    node->distance = result.distance;
    node->left = node->right = node->child = node->parent = NULL;
    node->mark = false;
    node->degree = 0;
    return node;
}

void binary_heap_decrease_key(BinaryHeap* heap, int vertex, double new_distance) {
    int pos = heap->positions[vertex];
    if (pos == -1 || heap->nodes[pos].distance <= new_distance) {
        return;  // Vertex not in heap or new distance isn't smaller
    }
    
    heap->nodes[pos].distance = new_distance;
    
    // Bubble up to maintain heap property
    int current = pos;
    while (current > 0) {
        int parent = (current - 1) / 2;
        if (heap->nodes[current].distance >= heap->nodes[parent].distance) break;
        
        // Swap with parent
        BinaryHeapNode temp = heap->nodes[current];
        heap->nodes[current] = heap->nodes[parent];
        heap->nodes[parent] = temp;
        
        // Update positions
        heap->positions[heap->nodes[current].vertex] = current;
        heap->positions[heap->nodes[parent].vertex] = parent;
        
        current = parent;
    }
}

bool binary_heap_empty(BinaryHeap* heap) {
    return heap->size == 0;
}

size_t binary_heap_size(BinaryHeap* heap) {
    return heap->size;
}

void binary_heap_destroy(BinaryHeap* heap) {
    free(heap->nodes);
    free(heap->positions);
    free(heap);
}

// Heap interface implementation
HeapInterface get_binary_heap_interface() {
    HeapInterface interface;
    interface.create = (Heap* (*)())binary_heap_create;
    interface.push = (void (*)(Heap*, int, double))binary_heap_push;
    interface.pop = binary_heap_pop_interface;
    interface.empty = (bool (*)(Heap*))binary_heap_empty;
    interface.size = (size_t (*)(Heap*))binary_heap_size;
    interface.decrease_key = (void (*)(Heap*, int, double))binary_heap_decrease_key;
    interface.destroy = (void (*)(Heap*))binary_heap_destroy;
    return interface;
}
