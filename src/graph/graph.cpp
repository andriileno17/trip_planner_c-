#include "graph.h"

Edge::Edge(Node* targetNode, double edgeWeight){
    target = targetNode;
    weight = edgeWeight;
}

Node::Node(Destination* city_info){
    info = city_info;
    min_distance = 100000.0;
    previous_node = nullptr;
    is_visited = false;
}

void Node::add_edge_internal(Node* target, double weight){
    edges.push_back(Edge(target, weight));
}

void Graph::add_node(Node* node) {
    nodes.push_back(node);
}

void Graph::add_edge(Node* source, Node* target, double weight) {
    source->add_edge_internal(target, weight);
}

Node* Graph::get_node_by_name(const std::string& name) {
    for (size_t i = 0; i < nodes.size(); i++) {
        if (nodes[i]->info != nullptr && nodes[i]->info->get_name() == name) {
            return nodes[i];
        }
    }
    return nullptr;
}

void DijkstraPathfinder::find_path(Graph* graph, Node* start) {
    for(size_t i = 0; i < graph->nodes.size(); i++) {
        graph->nodes[i]->min_distance = 100000.0;
        graph->nodes[i]->previous_node = nullptr;
        graph->nodes[i]->is_visited = false;
    }

    start->min_distance = 0.0;

    for(size_t i = 0; i < graph->nodes.size(); i++) {
        Node* current_node = get_closest_unvisited_node(graph);

        if(current_node == nullptr || current_node->min_distance == 100000.0) {
            break;
        }

        current_node->is_visited = true;

        for(size_t j = 0; j < current_node->edges.size(); j++) {
            Node* neighbor = current_node->edges[j].target;
            double edge_weight = current_node->edges[j].weight;

            if(!neighbor->is_visited && current_node->min_distance + edge_weight < neighbor->min_distance) {
                neighbor->min_distance = current_node->min_distance + edge_weight;
                neighbor->previous_node = current_node;
            }
        }
    }
}

void DijkstraPathfinder::print_path(Node* target) {
    if(target->min_distance == 100000.0){
        std::cout << "Path to " << target->info->get_name() << " does not exist" << std::endl;
        return;
    }
    std::cout << "Path to " << target->info->get_name() << ": " << target->min_distance << " km ";
    print_path_recursive(target);
    std::cout << std::endl;
}

Node* DijkstraPathfinder::get_closest_unvisited_node(Graph* graph) {
    Node* closest_node = nullptr;
    double min_dist = 100000.0;

    for(size_t i = 0; i < graph->nodes.size(); i++) {
        Node* node = graph->nodes[i];
        if(!node->is_visited && node->min_distance < min_dist) {
            min_dist = node->min_distance;
            closest_node = node;
        }
    }

    return closest_node;
}

void DijkstraPathfinder::print_path_recursive(Node* node) {
    if(node == nullptr) return;
    print_path_recursive(node->previous_node);
    std::cout << node->info->get_name() << " ";
}