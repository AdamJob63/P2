#include "include/dijkstra.h"
#include "include/graph.h"
#include <stdio.h>

int main() {
    printf("DEBUG: Creating test graph...\n");
    Graph* graph = create_sample_graph();
    if (graph == NULL) {
        printf("ERROR: Failed to create graph\n");
        return 1;
    }
    graph_t* g = (graph_t*)graph;
    printf("DEBUG: Graph created with %d vertices, %d edges\n", 
           g->num_vertices, g->num_edges);
    
    printf("DEBUG: Testing Fibonacci heap...\n");
    dijkstra_result_t* result = dijkstra_run((graph_t*)graph, 0, HEAP_TYPE_FIBONACCI);
    
    if (result == NULL) {
        printf("ERROR: Dijkstra returned NULL\n");
        return 1;
    }
    
    printf("DEBUG: Dijkstra completed successfully\n");
    printf("Distance to vertex 0: %d\n", dijkstra_get_distance(result, 0));
    printf("Distance to vertex 1: %d\n", dijkstra_get_distance(result, 1));
    
    dijkstra_result_free(result);
    graph_free((graph_t*)graph);
    
    return 0;
}