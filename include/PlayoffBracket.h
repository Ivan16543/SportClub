#pragma once
#include <vector>
#include <memory>
#include "Match.h"

class PlayoffBracket {
    std::vector<std::shared_ptr<Match>> matches;
    std::shared_ptr<Team> champion;
public:
    void generate(const std::vector<std::shared_ptr<Team>>& seededTeams);
    void simulate();
    std::shared_ptr<Team> getChampion() const;
    std::vector<std::shared_ptr<Match>> getMatches() const;
};