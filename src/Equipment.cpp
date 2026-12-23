#include "Equipment.h"

Equipment::Equipment(std::string n, int q, std::string c) 
    : name(n), quantity(q), condition(c) {}

std::string Equipment::getName() const { return name; }
int Equipment::getQuantity() const { return quantity; }
std::string Equipment::getCondition() const { return condition; }
void Equipment::repair() { condition = "Good"; }