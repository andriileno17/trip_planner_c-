#include "transport.h"

Destination::Destination(std::string input_city_name, double input_latitude, double input_longtitude){
    city_name = input_city_name;
    latitude = input_latitude;
    longitude = input_longtitude;
}

Train::Train(std::string input_from, std::string input_to, int input_time_of_departure, int input_trip_duration, int input_price){
    from = input_from;
    to = input_to;
    time_of_departure = input_time_of_departure;
    trip_duration = input_trip_duration;
    price = input_price;
}

void Destination::set_data(std::string input_city_name, double input_latitude, double input_longtitude) {
    city_name = input_city_name;
    latitude = input_latitude;
    longitude = input_longtitude;
}

std::string Destination::get_name() const {
    return city_name;
}

double Destination::get_lat() const {
    return latitude;
}

double Destination::get_lon() const {
    return longitude;
}

double Destination::to_rad(double degree) const {
    return degree * (3.1415 / 180.0);
}

void Train::set_data(std::string input_from, std::string input_to, int input_time_of_departure, int input_trip_duration, int input_price) {
    from = input_from;
    to = input_to;
    time_of_departure = input_time_of_departure;
    trip_duration = input_trip_duration;
    price = input_price;
}

std::string Train::get_from(){
    return from;
}

std::string Train::get_to(){
    return to;
}

int Train::get_price(){
    return price;
}

double calculate_haversine(const Destination& d1, const Destination& d2) {
    const double R = 6371.0;

    double lat1 = d1.to_rad(d1.get_lat());
    double lat2 = d2.to_rad(d2.get_lat());
    double dLat = d1.to_rad(d2.get_lat() - d1.get_lat());
    double dLon = d1.to_rad(d2.get_lon() - d1.get_lon());

    double a = std::pow(std::sin(dLat / 2), 2) +
               std::cos(lat1) * std::cos(lat2) *
               std::pow(std::sin(dLon / 2), 2);

    double c = 2 * std::atan2(std::sqrt(a), std::sqrt(1 - a));
    
    return R * c;
}