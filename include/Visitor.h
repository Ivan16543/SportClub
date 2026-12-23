#pragma once
#include <string>
class Visitor {
    std::string name;
    bool hasSubscription;
public:
    Visitor(std::string n, bool sub) : name(n), hasSubscription(sub) {}
    std::string getName() const { return name; }
    bool hasSub() const { return hasSubscription; }
};