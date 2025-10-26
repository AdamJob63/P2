#include "../include/pairing_heap.h"
#include <stdlib.h>

PairingHeap* pairing_heap_create() {
    PairingHeap* heap = malloc(sizeof(PairingHeap));
    heap->root = NULL;
    heap->size = 0;
    heap->nodes = malloc(MAX_NODES * sizeof(PairingHeapNode*));
    for (int i = 0; i < MAX_NODES; i++) {
        heap->nodes[i] = NULL;
    }
    return heap;
}

PairingHeapNode* pairing_heap_merge(PairingHeapNode* a, PairingHeapNode* b) {
    if (a == NULL) return b;
    if (b == NULL) return a;
    
    if (a->distance < b->distance) {
        // Make b the first child of a
        b->sibling = a->child;
        if (a->child != NULL) {
            a->child->prev = b;
        }
        a->child = b;
        b->prev = a;
        return a;
    } else {
        // Make a the first child of b
        a->sibling = b->child;
        if (b->child != NULL) {
            b->child->prev = a;
        }
        b->child = a;
        a->prev = b;
        return b;
    }
}

PairingHeapNode* pairing_heap_merge_pairs(PairingHeapNode* first) {
    if (first == NULL || first->sibling == NULL) {
        return first;
    }
    
    // Take pairs and merge them
    PairingHeapNode* second = first->sibling;
    PairingHeapNode* rest = second->sibling;
    
    first->sibling = NULL;
    second->sibling = NULL;
    
    return pairing_heap_merge(pairing_heap_merge(first, second), 
                             pairing_heap_merge_pairs(rest));
}

void pairing_heap_push(PairingHeap* heap, int vertex, double distance) {
    PairingHeapNode* new_node = malloc(sizeof(PairingHeapNode));
    new_node->vertex = vertex;
    new_node->distance = distance;
    new_node->child = NULL;
    new_node->sibling = NULL;
    new_node->prev = NULL;
    
    heap->nodes[vertex] = new_node;  // Store for decrease-key access
    heap->root = pairing_heap_merge(heap->root, new_node);
    heap->size++;
}

PairingHeapNode* pairing_heap_pop(PairingHeap* heap) {
    if (heap->root == NULL) return NULL;
    
    PairingHeapNode* old_root = heap->root;
    heap->nodes[old_root->vertex] = NULL;  // Remove from node map
    
    // Merge all children to form new heap
    heap->root = pairing_heap_merge_pairs(heap->root->child);
    if (heap->root != NULL) {
        heap->root->prev = NULL;
    }
    
    heap->size--;
    return old_root;  // Caller must free this node
}

void pairing_heap_decrease_key(PairingHeap* heap, int vertex, double new_distance) {
    PairingHeapNode* node = heap->nodes[vertex];
    if (node == NULL || node->distance <= new_distance) {
        return;  // Node not found or new distance isn't smaller
    }
    
    node->distance = new_distance;
    
    // If it's not the root, cut it out and merge back
    if (node != heap->root) {
        if (node->prev->child == node) {
            node->prev->child = node->sibling;
        } else {
            node->prev->sibling = node->sibling;
        }
        
        if (node->sibling != NULL) {
            node->sibling->prev = node->prev;
        }
        
        node->sibling = NULL;
        node->prev = NULL;
        heap->root = pairing_heap_merge(heap->root, node);
    }
}

bool pairing_heap_empty(PairingHeap* heap) {
    return heap->root == NULL;
}

size_t pairing_heap_size(PairingHeap* heap) {
    return heap->size;
}

void pairing_heap_destroy(PairingHeap* heap) {
    // Implement proper tree destruction
    free(heap->nodes);
    free(heap);
}

HeapInterface get_pairing_heap_interface() {
    HeapInterface interface;
    interface.create = (Heap* (*)())pairing_heap_create;
    interface.push = (void (*)(Heap*, int, double))pairing_heap_push;
    interface.pop = (HeapNode* (*)(Heap*))pairing_heap_pop;
    interface.empty = (bool (*)(Heap*))pairing_heap_empty;
    interface.size = (size_t (*)(Heap*))pairing_heap_size;
    interface.decrease_key = (void (*)(Heap*, int, double))pairing_heap_decrease_key;
    interface.destroy = (void (*)(Heap*))pairing_heap_destroy;
    return interface;
}
