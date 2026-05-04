#pragma once
#include <iostream>
#include <vector>

#include "Substance.h"

class Cup{
    std::vector<Substance> substances;
    std::vector<double> volumes;
    double cup_size;
public:
    Cup(double cup_size);
    Cup();

    void add(Substance substance, double volume_in_ml);
    void add(std::string name, double volume_in_ml);
    void volPerc(std::string name, double perc);
    void masPerc(std::string name, double perc);
    void przelej(Cup &kubek);
    void show();
private:
    void volume_percentage();
    void mass_percentage();
    int get_substance_id(std::string name);
    int sub_in_cup_id(std::string name);
};