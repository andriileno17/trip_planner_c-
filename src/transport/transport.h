#pragma once
#include <string>
#include <cmath>

class Destination {
    private:
        std::string city_name;
        double latitude;
        double longitude;

    public:
        Destination(std::string input_city_name = "", double input_latitude = 0.0, double input_longtitude = 0.0);

        void set_data(std::string input_city_name, double input_latitude, double input_longtitude);

        std::string get_name() const;
        double get_lat() const ;
        double get_lon() const ;

        double to_rad(double degree) const;
};

class Train{
    private:
        std::string from, to;
        int time_of_departure, trip_duration, price;

    public:
        Train(std::string input_from = "", std::string input_to = "", int input_time_of_departure = 0, int input_trip_duration = 0, int input_price = 0);

        void set_data(std::string input_from, std::string input_to, int input_time_of_departure, int input_trip_duration, int input_price);

        std::string get_from();
        std::string get_to();
        int get_price();
};

double calculate_haversine(const Destination& d1, const Destination& d2);