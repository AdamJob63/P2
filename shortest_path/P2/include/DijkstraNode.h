#ifndef DIJKSTRA_NODE_H
#define DIJKSTRA_NODE_H

#include <functional>

/**
 * @brief Node structure for Dijkstra's algorithm priority queue
 */
struct DijkstraNode {
    int node_id;
    int distance;
    
    DijkstraNode(int id = -1, int dist = 0) : node_id(id), distance(dist) {}
    
    // For min-heap: smaller distance has higher priority
    bool operator>(const DijkstraNode& other) const {
        return distance > other.distance;
    }
    
    bool operator<(const DijkstraNode& other) const {
        return distance < other.distance;
    }
    
    bool operator==(const DijkstraNode& other) const {
        return node_id == other.node_id;
    }
    
    // For debugging
    friend std::ostream& operator<<(std::ostream& os, const DijkstraNode& node) {
        os << "Node(" << node.node_id << ", dist=" << node.distance << ")";
        return os;
    }
};

// Hash function for DijkstraNode (needed for unordered_map in BinaryHeap)
namespace std {
    template<>
    struct hash<DijkstraNode> {
        size_t operator()(const DijkstraNode& node) const {
            return hash<int>()(node.node_id);
        }
    };
}

#endif // DIJKSTRA_NODE_H
