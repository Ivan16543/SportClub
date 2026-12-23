#pragma once
#include <string>
#include <vector>
#include <map>
#include <utility>
struct TeamCareer { std::string sport, team; int matches=0, wins=0, trophies=0; };
struct TransferRecord { std::string sport, fromTeam, toTeam, date; };
class Athlete {
    std::string name; std::vector<std::string> sports;
    std::map<std::string,std::string> teamsBySport;
    int rating=0, matchesPlayed=0, wins=0;
    std::vector<TransferRecord> transfers;
    std::map<std::string,TeamCareer> career;
public:
    Athlete(std::string n,std::vector<std::string> s,std::string team=""):name(std::move(n)),sports(std::move(s)){if(!team.empty()&&!sports.empty())teamsBySport[sports.front()]=team;}
    std::string getName()const{return name;} std::vector<std::string> getSports()const{return sports;}
    std::string getTeam()const{std::string r;for(const auto&e:teamsBySport){if(!r.empty())r+=", ";r+=e.second+" ("+e.first+")";}return r;}
    std::string getTeam(const std::string&s)const{auto i=teamsBySport.find(s);return i==teamsBySport.end()?std::string{}:i->second;}
    int getRating()const{return rating;} int getMatchesPlayed()const{return matchesPlayed;} int getWins()const{return wins;}
    void recordMatch(bool won){++matchesPlayed;if(won)++wins;}
    void recordMatch(const std::string&s,const std::string&t,bool won){recordMatch(won);auto&c=career[s+"|"+t];c.sport=s;c.team=t;++c.matches;if(won)++c.wins;}
    void addRating(int r){rating+=r;}
    void setTeam(std::string t){if(!sports.empty())setTeam(sports.front(),t,"");}
    void setTeam(const std::string&s,const std::string&t,const std::string&date){std::string old=getTeam(s);if(old==t)return;if(!old.empty())transfers.push_back({s,old,t,date});teamsBySport[s]=t;auto&c=career[s+"|"+t];c.sport=s;c.team=t;}
    void addTrophy(const std::string&s,const std::string&t){auto&c=career[s+"|"+t];c.sport=s;c.team=t;++c.trophies;}
    const std::vector<TransferRecord>&getTransfers()const{return transfers;}
    std::vector<TeamCareer>getCareer()const{std::vector<TeamCareer>r;for(const auto&e:career)r.push_back(e.second);return r;}
};