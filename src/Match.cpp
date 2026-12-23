#include "Match.h"
#include <cstdlib>

Match::Match(std::shared_ptr<Team> h, std::shared_ptr<Team> a, bool playoff)
    : home(h), away(a), homeScore(0), awayScore(0), isPlayoff(playoff) {}

void Match::play() {
    homeScore = rand() % 5;
    awayScore = rand() % 5;
    if (isPlayoff && homeScore == awayScore) homeScore++;
}

std::shared_ptr<Team> Match::getWinner() const {
    if (homeScore > awayScore) return home;
    if (awayScore > homeScore) return away;
    return nullptr;
}

std::string Match::getResult() const {
    return home->getName() + " " + std::to_string(homeScore) + " : " + 
           std::to_string(awayScore) + " " + away->getName();
}