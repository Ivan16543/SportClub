#include "Coach.h"
Coach::Coach(std::string n, std::string spec) : name(n), specialization(spec) {}
std::string Coach::getName() const { return name; }