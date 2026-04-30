#include "graph.h"
#include <iostream>

Edge::Edge(Node* targetNode, double edgeWeight, double edgeCost, std::string edgeType) {
    target = targetNode;
    weight = edgeWeight;
    cost = edgeCost;
    type = edgeType;
}

Node::Node(Destination* city_info) {
    info = city_info;
    min_distance = 100000.0;
    total_cost = 0.0;
    transport_used = "";
    previous_node = nullptr;
    is_visited = false;
}

void Node::add_edge_internal(Node* target, double weight, double cost, std::string type) {
    edges.push_back(Edge(target, weight, cost, type));
}

void Graph::add_node(Node* node) {
    nodes.push_back(node);
}

void Graph::add_edge(Node* source, Node* target, double weight, double cost, std::string type) {
    source->add_edge_internal(target, weight, cost, type);
}

Node* DijkstraPathfinder::get_closest_unvisited_node(Graph* graph) {
    double min = 100000.0;
    Node* closest = nullptr;
    for (size_t i = 0; i < graph->nodes.size(); i++) {
        if (!graph->nodes[i]->is_visited && graph->nodes[i]->min_distance <= min) {
            min = graph->nodes[i]->min_distance;
            closest = graph->nodes[i];
        }
    }
    return closest;
}

void DijkstraPathfinder::find_path(Graph* graph, Node* start) {
    for (size_t i = 0; i < graph->nodes.size(); i++) {
        graph->nodes[i]->min_distance = 100000.0;
        graph->nodes[i]->total_cost = 0.0;
        graph->nodes[i]->transport_used = "";
        graph->nodes[i]->previous_node = nullptr;
        graph->nodes[i]->is_visited = false;
    }

    start->min_distance = 0.0;

    for (size_t i = 0; i < graph->nodes.size(); i++) {
        Node* current_node = get_closest_unvisited_node(graph);
        if (current_node == nullptr || current_node->min_distance == 100000.0) break;
        current_node->is_visited = true;

        for (size_t j = 0; j < current_node->edges.size(); j++) {
            Node* neighbor = current_node->edges[j].target;
            double edge_weight = current_node->edges[j].weight;
            double edge_cost = current_node->edges[j].cost;
            std::string edge_type = current_node->edges[j].type;

            if (!neighbor->is_visited && current_node->min_distance + edge_weight < neighbor->min_distance) {
                neighbor->min_distance = current_node->min_distance + edge_weight;
                neighbor->total_cost = current_node->total_cost + edge_cost;
                neighbor->transport_used = edge_type;
                neighbor->previous_node = current_node;
            }
        }
    }
}

void DijkstraPathfinder::print_path(Node* target) {
    if (target->min_distance == 100000.0) {
        std::cout << "Шляху до " << target->info->get_name() << " не існує." << std::endl;
        return;
    }
    std::cout << "\n================ РЕЗУЛЬТАТ ПОШУКУ ================" << std::endl;
    std::cout << "Місто призначення: " << target->info->get_name() << std::endl;
    std::cout << "Загальна відстань: " << target->min_distance << " км" << std::endl;
    std::cout << "Загальна вартість: " << target->total_cost << " грн" << std::endl;
    std::cout << "Маршрут: \n";
    print_path_recursive(target);
    std::cout << "\n==================================================" << std::endl;
}

void DijkstraPathfinder::print_path_recursive(Node* node) {
    if (node == nullptr) return;
    print_path_recursive(node->previous_node);
    
    if (node->previous_node != nullptr) {
        std::cout << " --(" << node->transport_used << ")--> ";
    }
    std::cout << node->info->get_name();
}