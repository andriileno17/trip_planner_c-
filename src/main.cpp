#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "graph.h"
#include "transport.h"

void read_cities_from_file(std::vector<Destination>& cities) {
    std::ifstream file("destinations.txt");
    std::string name;
    double lat, lon;
    while (file >> name >> lat >> lon) {
        cities.push_back(Destination(name, lat, lon));
    }
    file.close();
}

void read_transport_data(std::vector<Train>& transport_list, const std::string& filename) {
    std::ifstream file(filename);
    std::string from, to;
    int time, duration;
    double price;  
    while (file >> from >> to >> time >> duration >> price) {
        transport_list.push_back(Train(from, to, time, duration, price));
    }
    file.close();
}

double get_ticket_price(std::vector<Train>& transport_list, const std::string& from, const std::string& to) {
    for (size_t i = 0; i < transport_list.size(); i++) {
        if (transport_list[i].get_from() == from && transport_list[i].get_to() == to) {
            return transport_list[i].get_price();
        }
    }
    return -1.0;
}

int main() {
    std::vector<Destination> cities_data;
    std::vector<Train> trains_data;
    std::vector<Train> planes_data;

    read_cities_from_file(cities_data);
    read_transport_data(trains_data, "trains.txt");
    read_transport_data(planes_data, "planes.txt");

    if (cities_data.size() < 2) {
        std::cout << "Недостатньо міст у файлі." << std::endl;
        return 0;
    }

    Graph map;

    for (size_t i = 0; i < cities_data.size(); i++) {
        map.add_node(new Node(&cities_data[i]));
    }

    for (size_t i = 0; i < cities_data.size(); i++) {
        for (size_t j = 0; j < cities_data.size(); j++) {
            if (i == j) continue;

            Node* start_node = map.nodes[i];
            Node* target_node = map.nodes[j];
            
            double distance = calculate_haversine(*(start_node->info), *(target_node->info));
            std::string from_name = start_node->info->get_name();
            std::string to_name = target_node->info->get_name();

            if (distance < 1.0) {
                map.add_edge(start_node, target_node, distance, 0.0, "Пішки");
            } 
            else {
                double train_price = get_ticket_price(trains_data, from_name, to_name);
                double plane_price = get_ticket_price(planes_data, from_name, to_name);
                bool has_transport = false;

                if (train_price != -1.0) {
                    map.add_edge(start_node, target_node, distance, train_price, "Поїзд");
                    has_transport = true;
                }
                
                if (plane_price != -1.0) {
                    map.add_edge(start_node, target_node, distance, plane_price, "Літак");
                    has_transport = true;
                }

                if (!has_transport) {
                    double car_price = distance * 5.0;
                    map.add_edge(start_node, target_node, distance, car_price, "Машина");
                }
            }
        }
    }

    std::cout << "---------- Доступні міста ----------" << std::endl;
    for (size_t i = 0; i < map.nodes.size(); i++) {
        std::cout << i << " - " << map.nodes[i]->info->get_name() << std::endl;
    }

    int start_index, target_index;
    std::cout << "\nВведіть індекс стартового міста: ";
    std::cin >> start_index;
    std::cout << "Введіть індекс цільового міста: ";
    std::cin >> target_index;

    if (start_index >= 0 && start_index < map.nodes.size() && target_index >= 0 && target_index < map.nodes.size()) {
        DijkstraPathfinder finder;
        finder.find_path(&map, map.nodes[start_index]);
        finder.print_path(map.nodes[target_index]);
    } else {
        std::cout << "Неправильний індекс!" << std::endl;
    }

    for (size_t i = 0; i < map.nodes.size(); i++) {
        delete map.nodes[i];
    }

    return 0;
}