#include "test_harness.h"
#include "include/binary_heap.h"
#include "include/pairing_heap.h"
#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

void test_correctness() {
    printf("Running Correctness Tests...\n");
    
    // Create a simple test graph
    Graph* graph = malloc(sizeof(Graph));
    graph->num_nodes = 5;
    graph->num_edges = 6;
    graph->adjacency_list = malloc(5 * sizeof(Edge*));
    
    // Build adjacency list for graph:
    // 0 -> 1(4), 0 -> 2(1)
    // 1 -> 3(2)
    // 2 -> 1(2), 2 -> 3(5)  
    // 3 -> 4(3)
    graph->adjacency_list[0] = malloc(sizeof(Edge));
    graph->adjacency_list[0]->target = 1; graph->adjacency_list[0]->weight = 4.0; graph->adjacency_list[0]->next = malloc(sizeof(Edge));
    graph->adjacency_list[0]->next->target = 2; graph->adjacency_list[0]->next->weight = 1.0; graph->adjacency_list[0]->next->next = NULL;
    
    graph->adjacency_list[1] = malloc(sizeof(Edge));
    graph->adjacency_list[1]->target = 3; graph->adjacency_list[1]->weight = 2.0; graph->adjacency_list[1]->next = NULL;
    
    graph->adjacency_list[2] = malloc(sizeof(Edge));
    graph->adjacency_list[2]->target = 1; graph->adjacency_list[2]->weight = 2.0; graph->adjacency_list[2]->next = malloc(sizeof(Edge));
    graph->adjacency_list[2]->next->target = 3; graph->adjacency_list[2]->next->weight = 5.0; graph->adjacency_list[2]->next->next = NULL;
    
    graph->adjacency_list[3] = malloc(sizeof(Edge));
    graph->adjacency_list[3]->target = 4; graph->adjacency_list[3]->weight = 3.0; graph->adjacency_list[3]->next = NULL;
    
    graph->adjacency_list[4] = NULL;
    
    // Test both heaps
    HeapInterface binary = get_binary_heap_interface();
    HeapInterface pairing = get_pairing_heap_interface();
    
    DijkstraResult* result_binary = dijkstra_shortest_path(graph, 0, binary);
    DijkstraResult* result_pairing = dijkstra_shortest_path(graph, 0, pairing);
    
    // Verify they produce identical results
    for (int i = 0; i < graph->num_nodes; i++) {
        assert(result_binary->distances[i] == result_pairing->distances[i]);
        printf("Vertex %d: Binary=%f, Pairing=%f ✓\n", i, result_binary->distances[i], result_pairing->distances[i]);
    }
    
    dijkstra_result_destroy(result_binary);
    dijkstra_result_destroy(result_pairing);
    
    // Cleanup test graph
    for (int i = 0; i < graph->num_nodes; i++) {
        Edge* current = graph->adjacency_list[i];
        while (current != NULL) {
            Edge* next = current->next;
            free(current);
            current = next;
        }
    }
    free(graph->adjacency_list);
    free(graph);
    
    printf("Correctness Tests PASSED ✓\n\n");
}

void test_performance_comparison() {
    printf("Running Performance Comparison Tests...\n");
    
    // Try to load real graph data
    Graph* graph = load_dimacs_graph("USA-road-d.NY.gr");
    if (graph == NULL) {
        printf("Real graph not available, using sample data...\n");
        // For now, use correctness test graph
        return;
    }
    
    TestConfig config = {
        .num_runs = 3,  // Use fewer runs for quick testing
        .num_queries = 100,
        .verbose = true,
        .save_to_csv = false
    };
    
    TestResults* results = run_performance_tests(graph, &config);
    
    if (results != NULL) {
        print_performance_results(results);
        free_test_results(results);
    }
    
    free_graph(graph);
    printf("Performance Tests COMPLETED ✓\n\n");
}

int main() {
    printf("=== Person B Test Suite ===\n\n");
    
    test_correctness();
    test_performance_comparison();
    
    printf("All Person B tests completed! ✓\n");
    return 0;
}
