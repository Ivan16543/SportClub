#include "Tournament.h"
#include <algorithm>
#include <cstdlib>

Tournament::Tournament(std::string n, std::string s) : name(n), sport(s) {}
std::string Tournament::getName() const { return name; }

void Tournament::addTeam(std::shared_ptr<Team> t) {
    if (t->getSport() == sport) participants.push_back(t);
}

void Tournament::simulateGroupStage() {
    for (size_t i = 0; i < participants.size(); ++i) {
        for (size_t j = i + 1; j < participants.size(); ++j) {
            int s1 = rand() % 4;
            int s2 = rand() % 4;
            participants[i]->updateStats(s1, s2);
            participants[j]->updateStats(s2, s1);
        }
    }
    std::sort(participants.begin(), participants.end(),
        [](auto a, auto b) { return a->getPoints() > b->getPoints(); });
}

void Tournament::generatePlayoff() {
    bracket.generate(participants);
}

void Tournament::simulateTournament() { bracket.simulate(); }
std::shared_ptr<Team> Tournament::getChampion() const { return bracket.getChampion(); }
std::vector<std::shared_ptr<Match>> Tournament::getMatches() const { return bracket.getMatches(); }
std::vector<std::shared_ptr<Team>> Tournament::getParticipants() const { return participants; }