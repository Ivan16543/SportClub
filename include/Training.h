#pragma once
#include <string>
#include <memory>
#include "Coach.h"
#include "Team.h"

class Training {
    std::string date;
    std::string location;
    std::shared_ptr<Coach> coach;
    std::shared_ptr<Team> team;
public:
    Training(std::string d, std::string loc);
    void setCoach(std::shared_ptr<Coach> c);
    void setTeam(std::shared_ptr<Team> t);
    std::string getInfo() const;
};