#pragma once
#include <string>

class Coach {
    std::string name;
    std::string specialization;
public:
    Coach(std::string n, std::string spec);
    std::string getName() const;
};