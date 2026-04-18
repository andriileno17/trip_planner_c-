#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "../transport/transport.h"

class Destination;

class Node;

class Edge {
    public:
        Node* target;
        double weight;

        Edge(Node* targetNode = nullptr, double edgeWeight = 0.0);
};

class Node {
    public:
        Destination* info;
        double min_distance;
        Node* previous_node;
        bool is_visited;

        std::vector<Edge> edges;

        Node(Destination* city_info = nullptr);

        void add_edge_internal(Node* target, double weight);
};

class Graph {
    public:
        std::vector<Node*> nodes;

        void add_node(Node* node);

        void add_edge(Node* source, Node* target, double weight);
        Node* get_node_by_name(const std::string& name);
};

class DijkstraPathfinder {
    public:
        void find_path(Graph* graph, Node* start);
        void print_path(Node* target);

    private:
        Node* get_closest_unvisited_node(Graph* graph);
        void print_path_recursive(Node* node);
};