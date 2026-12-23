#pragma once
#include <map>
#include <vector>
#include <memory>
#include <string>
#include <utility>
#include "Team.h"
#include "Athlete.h"

enum class TournamentState { None, GroupStageDone, PlayoffDone };
enum class TournamentFormat { RoundRobin, Playoff, Mixed };

struct PlayoffMatchDisplay {
    std::string teamA;
    std::string teamB;
    int scoreA = 0;
    int scoreB = 0;
    bool teamAWinner = false;
};

class ClubManager {
    std::map<std::string, std::vector<std::shared_ptr<Team>>> teamsBySport;
    std::vector<std::shared_ptr<Athlete>> athletes;
    std::map<std::string, TournamentState> tourStates;
    std::map<std::string, int> tournamentTeamCounts;
    std::map<std::string, bool> activeTournaments;
    // Защита от повторного начисления трофея в рамках одного турнира.
    std::map<std::string, bool> trophyAwarded;
    std::map<std::string, std::vector<int>> manualPlayoffOrder;
    std::map<std::string, std::vector<std::string>> matchHistory;
    std::map<std::string, std::string> playoffBracketHtml;
    std::map<std::string, std::vector<std::vector<PlayoffMatchDisplay>>> playoffRoundsDisplay;
    std::map<std::string, PlayoffMatchDisplay> thirdPlaceDisplay;
    std::map<std::string, bool> hasThirdPlaceDisplay;
    
    std::string currentTournamentName;
    std::string currentTournamentDate;
    TournamentFormat currentFormat;

public:
    void addTeam(const std::string& sport, const std::string& name, const std::string& transferDate);
    int getRequiredAthletes(const std::string& sport) const;
    int getMaxAthletes(const std::string& sport) const;
    void addAthlete(const std::string& name, const std::vector<std::string>& sports);
    void addPlayerToTeam(const std::string& playerName, const std::string& sport, const std::string& teamName);
    bool transferAthlete(const std::string& playerName, const std::string& sport, const std::string& teamName, const std::string& date);

    bool createTournament(const std::string& name, const std::string& date, const std::string& sport, int numTeams, int formatIndex);
    
    void manualDrawPlayoff(const std::string& sport, const std::vector<std::pair<int, int>>& matches);

    void simulateGroupStage(const std::string& sport);
    void startPlayoff(const std::string& sport);
    void resetTournament(const std::string& sport);

    std::vector<std::shared_ptr<Team>> getTeams(const std::string& sport) const;
    std::vector<std::shared_ptr<Athlete>> getAthletes() const { return athletes; }
    std::vector<std::shared_ptr<Athlete>> getAvailableAthletes(const std::string& sport) const;
    
    TournamentState getState(const std::string& sport) const;
    bool hasTournament(const std::string& sport) const;
    int getTournamentTeamCount(const std::string& sport) const;
    std::string getResultsLog(const std::string& sport) const;
    std::string getPlayoffBracketHTML(const std::string& sport) const;
    std::vector<std::vector<PlayoffMatchDisplay>> getPlayoffRoundsDisplay(const std::string& sport) const;
    bool getThirdPlaceDisplay(const std::string& sport, PlayoffMatchDisplay& match) const;
    
    std::string getTournamentName() const { return currentTournamentName; }
    std::string getTournamentDate() const { return currentTournamentDate; }
    std::string getTournamentFormat() const { return (currentFormat == TournamentFormat::RoundRobin) ? "Круговая" : (currentFormat == TournamentFormat::Playoff) ? "Плей-офф" : "Смешанная"; }
};