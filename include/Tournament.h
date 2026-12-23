#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Team.h"
#include "PlayoffBracket.h"

class Tournament {
    std::string name;
    std::string sport;
    std::vector<std::shared_ptr<Team>> participants;
    PlayoffBracket bracket;
public:
    Tournament(std::string n, std::string s);
    std::string getName() const;
    void addTeam(std::shared_ptr<Team> t);
    void simulateGroupStage();
    void generatePlayoff();
    void simulateTournament();
    std::shared_ptr<Team> getChampion() const;
    std::vector<std::shared_ptr<Match>> getMatches() const;
    std::vector<std::shared_ptr<Team>> getParticipants() const;
};