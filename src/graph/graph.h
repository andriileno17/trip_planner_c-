#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <string>
#include "transport.h"

class Node;

class Edge {
public:
    Node* target;
    double weight;
    double cost;
    std::string type;

    Edge(Node* targetNode = nullptr, double edgeWeight = 0.0, double edgeCost = 0.0, std::string edgeType = "");
};

class Node {
public:
    Destination* info;
    double min_distance;
    double total_cost;
    std::string transport_used;
    Node* previous_node;
    bool is_visited;
    std::vector<Edge> edges;

    Node(Destination* city_info = nullptr);
    void add_edge_internal(Node* target, double weight, double cost, std::string type);
};

class Graph {
public:
    std::vector<Node*> nodes;

    void add_node(Node* node);
    void add_edge(Node* source, Node* target, double weight, double cost, std::string type);
};

class DijkstraPathfinder {
public:
    Node* get_closest_unvisited_node(Graph* graph);
    void find_path(Graph* graph, Node* start);
    void print_path(Node* target);
    void print_path_recursive(Node* node);
};

#endif