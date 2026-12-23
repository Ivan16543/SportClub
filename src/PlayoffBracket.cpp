#include "PlayoffBracket.h"
#include <algorithm>

void PlayoffBracket::generate(const std::vector<std::shared_ptr<Team>>& seededTeams) {
    matches.clear();
    champion = nullptr;
    if (seededTeams.size() < 2) return;

    size_t numTeams = seededTeams.size();
    for (size_t i = 0; i < numTeams / 2; ++i) {
        matches.push_back(std::make_shared<Match>(seededTeams[i], seededTeams[numTeams - 1 - i], true));
    }
}

void PlayoffBracket::simulate() {
    if (matches.empty()) return;
    
    std::vector<std::shared_ptr<Team>> currentWinners;
    for (auto& m : matches) {
        m->play();
        currentWinners.push_back(m->getWinner());
    }

    while (currentWinners.size() > 1) {
        std::vector<std::shared_ptr<Team>> nextWinners;
        for (size_t i = 0; i < currentWinners.size(); i += 2) {
            auto m = std::make_shared<Match>(currentWinners[i], currentWinners[i+1], true);
            m->play();
            matches.push_back(m);
            nextWinners.push_back(m->getWinner());
        }
        currentWinners = nextWinners;
    }
    champion = currentWinners[0];
}

std::shared_ptr<Team> PlayoffBracket::getChampion() const { return champion; }
std::vector<std::shared_ptr<Match>> PlayoffBracket::getMatches() const { return matches; }