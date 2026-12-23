#include "TournamentManager.h"

void TournamentManager::createTournament(const std::string& sport) {
    tournaments[sport] = std::make_unique<Tournament>(sport + " Cup", sport);
}

Tournament* TournamentManager::getTournament(const std::string& sport) const {
    auto it = tournaments.find(sport);
    if (it != tournaments.end()) return it->second.get();
    return nullptr;
}