#include "Team.h"

Team::Team(std::string n, std::string s, std::string date)
    : name(n), sport(s), points(0), matchesPlayed(0), wins(0), otWins(0), otLosses(0), draws(0), losses(0), trophies(0), totalTime(0.0), transferDate(date) {}

std::string Team::getName() const { return name; }
std::string Team::getSport() const { return sport; }
int Team::getPoints() const { return points; }
int Team::getMatches() const { return matchesPlayed; }
int Team::getWins() const { return wins; }
int Team::getOtWins() const { return otWins; }
int Team::getOtLosses() const { return otLosses; }
int Team::getDraws() const { return draws; }
int Team::getLosses() const { return losses; }
int Team::getTrophies() const { return trophies; }
double Team::getTotalTime() const { return totalTime; }
std::string Team::getTransferDate() const { return transferDate; }
void Team::setName(const std::string& n) { name = n; }
void Team::addTrophy() { trophies++; }
void Team::resetStats() {
    points = 0; matchesPlayed = 0; wins = 0; otWins = 0; otLosses = 0; draws = 0; losses = 0; totalTime = 0.0;
}
void Team::updateStats(int scored, int conceded) {
    matchesPlayed++;
    if (scored > conceded) { wins++; points += 3; }
    else if (scored == conceded) { draws++; points += 1; }
    else { losses++; }
}
void Team::updateHockeyStats(int scored, int conceded, int type) {
    matchesPlayed++;
    if (type == 0) { wins++; points += 3; }
    else { 
        if (scored > conceded) { otWins++; points += 2; }
        else { otLosses++; points += 1; }
    }
}
void Team::updateTime(double t) { totalTime = t; }