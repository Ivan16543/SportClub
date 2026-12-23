#pragma once
#include <memory>
#include <string>
#include "Team.h"

class Match {
    std::shared_ptr<Team> home;
    std::shared_ptr<Team> away;
    int homeScore;
    int awayScore;
    bool isPlayoff;
public:
    Match(std::shared_ptr<Team> h, std::shared_ptr<Team> a, bool playoff);
    void play();
    std::shared_ptr<Team> getWinner() const;
    std::string getResult() const;
    int getHomeScore() const { return homeScore; }
    int getAwayScore() const { return awayScore; }
};