#pragma once
#include <string>
class Subscription {
    std::string type;
    bool active;
public:
    explicit Subscription(std::string t) : type(t), active(true) {}
    bool isActive() const { return active; }
};