#pragma once
#include <map>
#include <memory>
#include <string>
#include "Tournament.h"

class TournamentManager {
    std::map<std::string, std::unique_ptr<Tournament>> tournaments;
public:
    void createTournament(const std::string& sport);
    Tournament* getTournament(const std::string& sport) const;
};