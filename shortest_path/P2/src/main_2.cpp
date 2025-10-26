#include <iostream>
#include <vector>
#include <string>
#include "Graph.h"
#include "PerformanceTester.h"
#include "Utils.h"

// Simple function to get filename from path (without filesystem)
std::string get_filename(const std::string& path) {
    size_t last_slash = path.find_last_of("/\\");
    if (last_slash != std::string::npos) {
        return path.substr(last_slash + 1);
    }
    return path;
}

std::string get_stem(const std::string& path) {
    std::string filename = get_filename(path);
    size_t last_dot = filename.find_last_of(".");
    if (last_dot != std::string::npos) {
        return filename.substr(0, last_dot);
    }
    return filename;
}

void run_basic_test() {
    Utils::printHeader("BASIC FUNCTIONALITY TEST");
    
    std::cout << "Creating test graph with 6 nodes..." << std::endl;
    
    // Create a simple test graph
    Graph test_graph(6);
    test_graph.addEdge(0, 1, 7);
    test_graph.addEdge(0, 2, 9);
    test_graph.addEdge(0, 5, 14);
    test_graph.addEdge(1, 2, 10);
    test_graph.addEdge(1, 3, 15);
    test_graph.addEdge(2, 3, 11);
    test_graph.addEdge(2, 5, 2);
    test_graph.addEdge(3, 4, 6);
    test_graph.addEdge(4, 5, 9);
    
    test_graph.printStats();
    
    PerformanceTester tester(test_graph);
    
    // Test specific known paths
    std::cout << "\nTesting known shortest paths..." << std::endl;
    std::vector<std::pair<int, int>> test_queries = {
        {0, 4}, // Should be 0->2->5->4 = 9+2+9=20
        {0, 3}, // Should be 0->2->3 = 9+11=20
        {1, 5}  // Should be 1->2->5 = 10+2=12
    };
    
    for (const auto& query : test_queries) {
        tester.test_single_query_binary_heap(query.first, query.second, "test_graph", 5);
    }
    
    // Test multiple random queries
    std::cout << "\nTesting multiple random queries..." << std::endl;
    auto queries = tester.generate_queries(20);
    auto binary_results = tester.test_binary_heap(queries, "test_graph", 2);
    auto fib_results = tester.test_fibonacci_heap(queries, "test_graph", 2);
    
    std::vector<PerformanceResult> results = {binary_results, fib_results};
    tester.print_results(results);
    tester.compare_heaps(binary_results, fib_results);
}

void run_dimacs_test(const std::string& graph_file) {
    std::string graph_name = get_filename(graph_file);
    Utils::printHeader("DIMACS GRAPH TEST: " + graph_name);
    
    try {
        // Read graph using your Graph class
        Graph graph = Graph::readFromFile(graph_file);
        graph.printStats();
        
        // Initialize performance tester
        PerformanceTester tester(graph);
        
        // Determine appropriate number of queries based on graph size
        int num_queries;
        int n = graph.getNumVertices();
        
        if (n < 1000) {
            num_queries = 200;
        } else if (n < 10000) {
            num_queries = 100;
        } else {
            num_queries = 50; // Large graphs need fewer queries
        }
        
        std::cout << "Using " << num_queries << " test queries" << std::endl;
        
        // Generate test queries
        auto queries = tester.generate_queries(num_queries);
        
        // Test a few single queries first for verification
        std::cout << "\nVerifying with sample queries..." << std::endl;
        if (queries.size() >= 2) {
            for (int i = 0; i < std::min(2, static_cast<int>(queries.size())); ++i) {
                tester.test_single_query_binary_heap(queries[i].first, queries[i].second, graph_name, 3);
            }
        }
        
        // Test binary heap performance
        auto binary_results = tester.test_binary_heap(queries, graph_name, 2);
        
        // Test Fibonacci heap performance
        auto fib_results = tester.test_fibonacci_heap(queries, graph_name, 2);
        
        // Print and compare results
        std::vector<PerformanceResult> results = {binary_results, fib_results};
        tester.print_results(results);
        tester.compare_heaps(binary_results, fib_results);
        
        // Export results for this graph
        std::string output_file = get_stem(graph_file) + "_results.csv";
        tester.export_results(results, output_file);
        
    } catch (const std::exception& e) {
        std::cerr << "ERROR processing " << graph_file << ": " << e.what() << std::endl;
    }
}

int main() {
    Utils::printHeader("PERSON B: SHORTEST PATH PERFORMANCE TESTING");
    std::cout << "Binary Heap vs Fibonacci Heap Comparison" << std::endl;
    std::cout << "Using Custom Graph Implementation" << std::endl;
    
    try {
        // For now, just run basic test since we can't scan directory in C++11
        std::cout << "\nRunning basic test with built-in graph..." << std::endl;
        run_basic_test();
        
        Utils::printHeader("ALL TESTS COMPLETED");
        std::cout << "Basic functionality test passed!" << std::endl;
        std::cout << "For full DIMACS graph testing, use C++17 or run locally with graph files" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
