#pragma once
#include <vector>
#include <memory>
#include "Team.h"

class Standings {
    std::vector<std::shared_ptr<Team>> rankedTeams;
public:
    void update(const std::vector<std::shared_ptr<Team>>& teams);
    std::vector<std::shared_ptr<Team>> getRankedTeams() const;
};