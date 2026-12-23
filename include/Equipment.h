#pragma once
#include <string>

class Equipment {
    std::string name;
    int quantity;
    std::string condition;

public:
    Equipment(std::string n, int q, std::string c);
    std::string getName() const;
    int getQuantity() const;
    std::string getCondition() const;
    void repair();
};
