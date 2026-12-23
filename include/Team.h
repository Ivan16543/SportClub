#pragma once
#include <string>
class Team {
    std::string name;
    std::string sport;
    int points;
    int matchesPlayed;
    int wins;
    int otWins;
    int otLosses;
    int draws;
    int losses;
    int trophies;
    double totalTime;
    std::string transferDate;
public:
    Team(std::string n, std::string s, std::string date);
    std::string getName() const;
    std::string getSport() const;
    int getPoints() const;
    int getMatches() const;
    int getWins() const;
    int getOtWins() const;
    int getOtLosses() const;
    int getDraws() const;
    int getLosses() const;
    int getTrophies() const;
    double getTotalTime() const;
    std::string getTransferDate() const;
    void setName(const std::string& n);
    void addTrophy();
    void resetStats();
    void updateStats(int scored, int conceded);
    void updateHockeyStats(int scored, int conceded, int type);
    void updateTime(double t);
};