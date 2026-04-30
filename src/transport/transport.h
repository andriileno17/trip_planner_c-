#ifndef TRANSPORT_H
#define TRANSPORT_H

#include <string>
#include <cmath>

class Destination {
private:
    std::string city_name;
    double latitude;
    double longitude;
public:
    Destination(std::string input_city_name, double input_latitude, double input_longitude);
    std::string get_name();
    double get_latitude();
    double get_longitude();
};

class Train {
private:
    std::string from;
    std::string to;
    int time_of_departure;
    int trip_duration;
    double price;
public:
    Train(std::string input_from, std::string input_to, int input_time_of_departure, int input_trip_duration, double input_price);
    std::string get_from();
    std::string get_to();
    double get_price();
};

double calculate_haversine(Destination& dest1, Destination& dest2);

#endif