#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "graph/graph.h"
#include "transport/transport.h"

void read_cities_from_file(std::vector<Destination>& cities) {
    std::ifstream file("destinations.txt");
    std::string name;
    double lat, lon;
    while (file >> name >> lat >> lon) {
        cities.push_back(Destination(name, lat, lon));
    }
    file.close();
}

void read_train_data_from_file(std::vector<Train>& trains) {
    std::ifstream file("trains.txt");
    std::string from, to;
    int time, duration, price;  
    while (file >> from >> to >> time >> duration >> price) {
        trains.push_back(Train(from, to, time, duration, price));
    }
    file.close();
}

int main(){
    std::vector<Destination> cities_data;
    std::vector<Train> trains_data;

    read_cities_from_file(cities_data);
    read_train_data_from_file(trains_data);

    if(cities_data.size() < 2){
        std::cout << "Not enough cities in the file." << std::endl;
        return 0;
    }

    Graph map;

    for(size_t i = 0; i < cities_data.size(); i++){
        map.add_node(new Node(&cities_data[i]));
    }

    for(size_t i = 0; i < trains_data.size(); i++){
        Node* start_node = map.get_node_by_name(trains_data[i].get_from());
        Node* target_node = map.get_node_by_name(trains_data[i].get_to());

        if(start_node != nullptr && target_node != nullptr){
            double distance = calculate_haversine(*(start_node->info), *(target_node->info));
            map.add_edge(start_node, target_node, distance);
        }
    }

    std::cout << "-----Available cities-----" << std::endl;
    for(size_t i = 0; i < map.nodes.size(); i++) {
        std::cout << map.nodes[i]->info->get_name() << " - " << i << std::endl;
    }

    int start_index, target_index;
    std::cout << "Enter yout start city: ";
    std::cin >> start_index;
    std::cout << "Enter your target city: ";
    std::cin >> target_index;

    if (start_index >= 0 && start_index < map.nodes.size() && target_index >= 0 && target_index < map.nodes.size()) {
        DijkstraPathfinder finder;
        finder.find_path(&map, map.nodes[start_index]);
        finder.print_path(map.nodes[target_index]);
    } else {
        std::cout << "Incorrect index!" << std::endl;
    }

    for(size_t i = 0; i < map.nodes.size(); i++) {
        delete map.nodes[i];
    }

    return 0;
}