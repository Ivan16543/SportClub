#include "Standings.h"
#include <algorithm>

void Standings::update(const std::vector<std::shared_ptr<Team>>& teams) {
    rankedTeams = teams;
    std::sort(rankedTeams.begin(), rankedTeams.end(),
        [](auto a, auto b) { return a->getPoints() > b->getPoints(); });
}

std::vector<std::shared_ptr<Team>> Standings::getRankedTeams() const {
    return rankedTeams;
}