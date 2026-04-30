#include "transport.h"

Destination::Destination(std::string input_city_name, double input_latitude, double input_longitude) {
    city_name = input_city_name;
    latitude = input_latitude;
    longitude = input_longitude;
}

std::string Destination::get_name() { return city_name; }
double Destination::get_latitude() { return latitude; }
double Destination::get_longitude() { return longitude; }

Train::Train(std::string input_from, std::string input_to, int input_time_of_departure, int input_trip_duration, double input_price) {
    from = input_from;
    to = input_to;
    time_of_departure = input_time_of_departure;
    trip_duration = input_trip_duration;
    price = input_price;
}

std::string Train::get_from() { return from; }
std::string Train::get_to() { return to; }
double Train::get_price() { return price; }

double calculate_haversine(Destination& dest1, Destination& dest2) {
    double lat1 = dest1.get_latitude() * M_PI / 180.0;
    double lon1 = dest1.get_longitude() * M_PI / 180.0;
    double lat2 = dest2.get_latitude() * M_PI / 180.0;
    double lon2 = dest2.get_longitude() * M_PI / 180.0;

    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;

    double a = sin(dlat / 2) * sin(dlat / 2) + cos(lat1) * cos(lat2) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return 6371.0 * c;
}