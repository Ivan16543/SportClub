#include "ClubManager.h"
#include <algorithm>
#include <cstdlib>
#include <cmath>
#include <QMessageBox>

int ClubManager::getRequiredAthletes(const std::string& sport) const {
    if (sport == "Football") return 11;
    if (sport == "Hockey" || sport == "Volleyball") return 6;
    return 1;
}
int ClubManager::getMaxAthletes(const std::string& sport) const {
    if (sport == "Football") return 23;
    if (sport == "Hockey") return 20;
    if (sport == "Volleyball") return 14;
    return 1;
}
void ClubManager::addTeam(const std::string& sport, const std::string& name, const std::string& transferDate) {
    auto& list = teamsBySport[sport];
    for (const auto& team : list) if (team->getName() == name) return;
    list.push_back(std::make_shared<Team>(name, sport, transferDate));
    tourStates[sport] = TournamentState::None;
}

void ClubManager::addAthlete(const std::string& name, const std::vector<std::string>& sports) {
    athletes.push_back(std::make_shared<Athlete>(name, sports));
}

void ClubManager::addPlayerToTeam(const std::string& playerName, const std::string& sport, const std::string& teamName) {
    transferAthlete(playerName, sport, teamName, currentTournamentDate);
}

bool ClubManager::transferAthlete(const std::string& playerName, const std::string& sport,
                                  const std::string& teamName, const std::string& date) {
    auto teamList = getTeams(sport);
    auto target = std::find_if(teamList.begin(), teamList.end(), [&](const auto& t) { return t->getName() == teamName; });
    if (target == teamList.end()) return false;
    int rosterCount = 0;
    for (const auto& athlete : athletes) if (athlete->getTeam(sport) == teamName && athlete->getName() != playerName) ++rosterCount;
    if (rosterCount >= getMaxAthletes(sport)) return false;
    for (auto& athlete : athletes) if (athlete->getName() == playerName) {
        const auto sports = athlete->getSports();
        if (std::find(sports.begin(), sports.end(), sport) == sports.end()) return false;
        athlete->setTeam(sport, teamName, date);
        return true;
    }
    return false;
}

bool ClubManager::createTournament(const std::string& name, const std::string& date, const std::string& sport, int numTeams, int formatIndex) {
    if (formatIndex == 1 && numTeams != 8 && numTeams != 16) {
        QMessageBox::warning(nullptr, "Неверное количество команд", "Для сетки плей-офф выберите 8 или 16 команд.");
        return false;
    }
    if (formatIndex == 2 && (numTeams < 8 || numTeams > 16)) {
        QMessageBox::warning(nullptr, "Неверное количество команд", "Для смешанного формата выберите от 8 до 16 команд.");
        return false;
    }
    auto& allTeams = teamsBySport[sport];
    
    if (allTeams.size() < numTeams) {
        QMessageBox::warning(nullptr, "Ошибка",
            QString("Недостаточно команд для турнира!\nДоступно: %1\nЗапрошено: %2").arg(allTeams.size()).arg(numTeams));
        return false;
    }
    const int minimum = getRequiredAthletes(sport);
    for (int i = 0; i < numTeams; ++i) {
        int roster = 0;
        for (const auto& athlete : athletes) if (athlete->getTeam(sport) == allTeams[i]->getName()) ++roster;
        if (roster < minimum) {
            QMessageBox::warning(nullptr, "Команда не допущена",
                QString("Команда «%1» не допущена: в составе %2 из необходимых %3 спортсменов. Добавьте игрока или выберите другой состав команд.")
                .arg(QString::fromStdString(allTeams[i]->getName())).arg(roster).arg(minimum));
            return false;
        }
    }

    currentTournamentName = name;
    currentTournamentDate = date;
    
    if (formatIndex == 0) currentFormat = TournamentFormat::RoundRobin;
    else if (formatIndex == 1) currentFormat = TournamentFormat::Playoff;
    else currentFormat = TournamentFormat::Mixed;

    tourStates[sport] = TournamentState::None;
    tournamentTeamCounts[sport] = numTeams;
    activeTournaments[sport] = true;
    trophyAwarded[sport] = false;
    manualPlayoffOrder.erase(sport);
    matchHistory[sport].clear();
    playoffRoundsDisplay[sport].clear();
    playoffBracketHtml[sport].clear();
    thirdPlaceDisplay.erase(sport);
    hasThirdPlaceDisplay[sport] = false;
    for (int i = 0; i < numTeams; ++i) allTeams[i]->resetStats();
    
    // Не удаляем команды, не попавшие в текущий турнир: состав участников
    // должен быть отдельным от общего списка команд клуба.
    return true;
}

std::vector<std::shared_ptr<Athlete>> ClubManager::getAvailableAthletes(const std::string& sport) const {
    std::vector<std::shared_ptr<Athlete>> res;
    for (auto& a : athletes) {
        auto sports = a->getSports();
        if (std::find(sports.begin(), sports.end(), sport) != sports.end()) {
            res.push_back(a);
        }
    }
    return res;
}

void ClubManager::manualDrawPlayoff(const std::string& sport, const std::vector<std::pair<int, int>>& matches) {
    auto& teams = teamsBySport[sport];
    matchHistory[sport].clear();
    manualPlayoffOrder[sport].clear();
    matchHistory[sport].push_back("=== РУЧНАЯ ЖЕРЕБЬЕВКА ПЛЕЙ-ОФФ ===");
    
    for (const auto& pair : matches) {
        auto t1 = teams[pair.first];
        auto t2 = teams[pair.second];
        manualPlayoffOrder[sport].push_back(pair.first);
        manualPlayoffOrder[sport].push_back(pair.second);
        matchHistory[sport].push_back("Пара: " + t1->getName() + " vs " + t2->getName());
    }
    
    tourStates[sport] = TournamentState::GroupStageDone;
}

void ClubManager::simulateGroupStage(const std::string& sport) {
    if (tourStates[sport] != TournamentState::None) return;
    auto& allTeams = teamsBySport[sport];
    const int requested = tournamentTeamCounts.count(sport) ? tournamentTeamCounts[sport] : static_cast<int>(allTeams.size());
    if (requested < 2 || allTeams.size() < static_cast<size_t>(requested)) return;
    std::vector<std::shared_ptr<Team>> teams(allTeams.begin(), allTeams.begin() + requested);
    matchHistory[sport].clear();

    if (currentFormat == TournamentFormat::Playoff) {
        matchHistory[sport].push_back("=== ФОРМАТ: ПЛЕЙ-ОФФ ===");
        matchHistory[sport].push_back("Ожидается ручная жеребьевка...");
        tourStates[sport] = TournamentState::GroupStageDone;
        return;
    }

    for (size_t i = 0; i < teams.size(); ++i) {
        for (size_t j = i + 1; j < teams.size(); ++j) {
            int s1, s2;
            std::string matchText;
            
            if (sport == "Hockey") {
                s1 = rand() % 5; s2 = rand() % 5;
                matchText = teams[i]->getName() + " " + std::to_string(s1) + " : " + std::to_string(s2) + " " + teams[j]->getName();
                if (s1 == s2) {
                    int type = (rand() % 2) + 1;
                    if (rand() % 2 == 0) s1++; else s2++;
                    matchText += (type == 1) ? " (OT)" : " (SO)";
                    teams[i]->updateHockeyStats(s1, s2, type);
                    teams[j]->updateHockeyStats(s2, s1, type);
                } else {
                    teams[i]->updateHockeyStats(s1, s2, 0);
                    teams[j]->updateHockeyStats(s2, s1, 0);
                }
            } else if (sport == "Swimming") {
                continue;
            } else {
                s1 = rand() % 4; s2 = rand() % 4;
                matchText = teams[i]->getName() + " " + std::to_string(s1) + " : " + std::to_string(s2) + " " + teams[j]->getName();
                teams[i]->updateStats(s1, s2);
                teams[j]->updateStats(s2, s1);
            }
            for (auto& athlete : athletes) {
                if (athlete->getTeam(sport) == teams[i]->getName()) { athlete->recordMatch(sport, teams[i]->getName(), s1 > s2); if (s1 > s2) athlete->addRating(3); }
                else if (athlete->getTeam(sport) == teams[j]->getName()) { athlete->recordMatch(sport, teams[j]->getName(), s2 > s1); if (s2 > s1) athlete->addRating(3); }
            }
            matchHistory[sport].push_back(matchText);
        }
    }

    if (sport == "Swimming") {
        for (auto& t : teams) {
            double time = 20.0 + (rand() % 100) / 10.0;
            t->updateTime(time);
            matchHistory[sport].push_back(t->getName() + " проплыл за " + std::to_string(time).substr(0, 5) + " сек");
        }
        std::sort(teams.begin(), teams.end(), [](auto a, auto b) { return a->getTotalTime() < b->getTotalTime(); });
    } else {
        std::sort(teams.begin(), teams.end(), [](auto a, auto b) { return a->getPoints() > b->getPoints(); });
    }

    // Сохраняем турнирную таблицу в порядке мест, чтобы смешанный формат
    // выводил в плей-офф именно первые восемь команд.
    for (size_t i = 0; i < teams.size(); ++i) allTeams[i] = teams[i];

    if (currentFormat == TournamentFormat::RoundRobin) {
        if (!teams.empty()) {
            auto champion = teams.front();
            // Трофей получает только победитель завершённого турнира и только один раз.
            if (!trophyAwarded[sport]) {
                champion->addTrophy();
                for (auto& athlete : athletes)
                    if (athlete->getTeam(sport) == champion->getName()) athlete->addTrophy(sport, champion->getName());
                trophyAwarded[sport] = true;
            }
            matchHistory[sport].push_back("ЧЕМПИОН КРУГОВОГО ТУРНИРА: " + champion->getName());
        }
        tourStates[sport] = TournamentState::PlayoffDone;
    } else {
        tourStates[sport] = TournamentState::GroupStageDone;
    }
}

void ClubManager::startPlayoff(const std::string& sport) {
    if (tourStates[sport] != TournamentState::GroupStageDone) return;
    auto& teams = teamsBySport[sport];
    const int tournamentCount = tournamentTeamCounts.count(sport) ? tournamentTeamCounts[sport] : static_cast<int>(teams.size());
    const int requested = currentFormat == TournamentFormat::Mixed ? std::min(8, tournamentCount) : tournamentCount;
    if (requested > static_cast<int>(teams.size()) || requested < 2) return;
    matchHistory[sport].push_back("\n=== ПЛЕЙ-ОФФ ===");
    if (currentFormat == TournamentFormat::Mixed && tournamentCount > 8)
        matchHistory[sport].push_back("В плей-офф выходят первые 8 команд по итогам кругового этапа: пары 1–8, 2–7, 3–6, 4–5.");
    playoffBracketHtml[sport].clear();
    playoffRoundsDisplay[sport].clear();
    thirdPlaceDisplay.erase(sport);
    hasThirdPlaceDisplay[sport] = false;
    size_t count = static_cast<size_t>(requested);
    if (count < 2) { matchHistory[sport].push_back("Недостаточно команд для плей-офф."); tourStates[sport] = TournamentState::PlayoffDone; return; }
    std::vector<int> seedOrder;
    auto manualIt = manualPlayoffOrder.find(sport);
    if (manualIt != manualPlayoffOrder.end() && manualIt->second.size() == count)
        seedOrder = manualIt->second;
    else if (count == 16) seedOrder = {0,15,7,8,4,11,3,12,5,10,2,13,6,9,1,14};
    else if (count == 8 && currentFormat == TournamentFormat::Mixed) seedOrder = {0,7,1,6,2,5,3,4};
    else if (count == 8) seedOrder = {0,7,3,4,2,5,1,6};
    else if (count == 4) seedOrder = {0,3,1,2};
    else seedOrder = {0,1};
    struct Result { std::shared_ptr<Team> a,b,winner; int sa=0,sb=0; };
    std::vector<std::vector<Result>> rounds;
    std::vector<std::shared_ptr<Team>> current;
    for (int i : seedOrder) if (i < static_cast<int>(teams.size())) current.push_back(teams[i]);
    auto esc=[](const std::string& v){std::string r;for(char c:v){if(c=='&')r+="&amp;";else if(c=='<')r+="&lt;";else if(c=='>')r+="&gt;";else if(c=='\"')r+="&quot;";else r+=c;}return r;};
    while (current.size() > 1) {
        std::vector<Result> round;
        std::vector<std::shared_ptr<Team>> next;
        for (size_t i=0;i+1<current.size();i+=2) {
            int a=rand()%5,b=rand()%5; if(a==b) ++a;
            auto winner=a>b?current[i]:current[i+1];
            round.push_back({current[i],current[i+1],winner,a,b}); next.push_back(winner);
            auto loser=a>b?current[i+1]:current[i];
            for(auto& athlete:athletes){
                if(athlete->getTeam(sport)==winner->getName()){athlete->recordMatch(sport,winner->getName(),true);athlete->addRating(10);}
                else if(athlete->getTeam(sport)==loser->getName()) athlete->recordMatch(sport,loser->getName(),false);
            }
        }
        rounds.push_back(round); current=next;
    }
    struct Result thirdPlace{};
    bool hasThirdPlace = rounds.size() >= 2 && rounds[rounds.size()-2].size() == 2;
    if (hasThirdPlace) {
        const auto& semis = rounds[rounds.size()-2];
        auto loser1 = semis[0].winner == semis[0].a ? semis[0].b : semis[0].a;
        auto loser2 = semis[1].winner == semis[1].a ? semis[1].b : semis[1].a;
        int x=rand()%5, y=rand()%5; if(x==y) ++x;
        thirdPlace = {loser1, loser2, x>y?loser1:loser2, x, y};
        matchHistory[sport].push_back("За 3-е место: "+loser1->getName()+" "+std::to_string(x)+" : "+std::to_string(y)+" "+loser2->getName());
    }
    playoffRoundsDisplay[sport].clear();
    for (const auto& round : rounds) {
        std::vector<PlayoffMatchDisplay> displayRound;
        for (const auto& match : round) {
            displayRound.push_back({match.a->getName(), match.b->getName(), match.sa, match.sb, match.winner == match.a});
        }
        playoffRoundsDisplay[sport].push_back(std::move(displayRound));
    }
    hasThirdPlaceDisplay[sport] = hasThirdPlace;
    if (hasThirdPlace) {
        thirdPlaceDisplay[sport] = {thirdPlace.a->getName(), thirdPlace.b->getName(), thirdPlace.sa, thirdPlace.sb, thirdPlace.winner == thirdPlace.a};
    } else {
        thirdPlaceDisplay.erase(sport);
    }
    auto champion = current.front();
    // Не начисляем трофеи финалистам, участникам матча за 3-е место или повторно.
    if (!trophyAwarded[sport]) {
        champion->addTrophy();
        for (auto& athlete : athletes)
            if (athlete->getTeam(sport) == champion->getName()) athlete->addTrophy(sport, champion->getName());
        trophyAwarded[sport] = true;
    }
    matchHistory[sport].push_back("ЧЕМПИОН: " + champion->getName());
    const std::vector<std::string> roundNames = {"1/8 ФИНАЛА","1/4 ФИНАЛА","ПОЛУФИНАЛЫ","ФИНАЛ"};
    const size_t baseRows = rounds.front().size();
    const int columnWidth = 250;
    const int canvasHeight = static_cast<int>(baseRows) * 92;
    const int canvasWidth = static_cast<int>(rounds.size()) * columnWidth;
    const int cardLeft = 8;
    const int cardWidth = 194;
    const int connectorStart = cardLeft + cardWidth + 4;
    const int connectorEnd = columnWidth + cardLeft - 8;
    const int connectorMiddle = (connectorStart + connectorEnd) / 2;

    std::string html = R"HTML(<html><head><meta charset="utf-8"><style>
*{box-sizing:border-box}html,body{margin:0;min-height:100%;font-family:Segoe UI,Arial,sans-serif;background:#f3f5f8;color:#263448}
body{padding:26px 30px 34px;overflow-x:auto}h2{text-align:center;color:#263b58;font-size:25px;letter-spacing:1px;margin:2px 0 28px;font-weight:700}
.bracket-scroll{width:100%;overflow-x:auto;padding:0 0 12px}.bracket{position:relative;margin:0 auto;width:)HTML" + std::to_string(canvasWidth) + R"HTML(px;height:)HTML" + std::to_string(canvasHeight) + R"HTML(px;min-width:)HTML" + std::to_string(canvasWidth) + R"HTML(px;display:flex;align-items:stretch}
.round{position:relative;flex:0 0 )HTML" + std::to_string(columnWidth) + R"HTML(px;height:100%;z-index:2}.round-title{height:36px;text-align:center;color:#62738b;font-size:13px;font-weight:700;letter-spacing:.5px;padding:8px 2px 0;white-space:nowrap}
.round-body{position:absolute;top:36px;bottom:0;left:0;right:0}.match{position:absolute;left:)HTML" + std::to_string(cardLeft) + R"HTML(px;width:)HTML" + std::to_string(cardWidth) + R"HTML(px;transform:translateY(-50%);display:flex;flex-direction:column;gap:7px}
.team-row{height:38px;display:flex;align-items:center;gap:8px;min-width:0}.team-name{height:38px;min-width:0;flex:1;display:flex;align-items:center;padding:0 11px;border:1px solid #cbd5e1;border-radius:9px;background:#fff;color:#2d3b50;font-size:13px;font-weight:600;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;box-shadow:0 1px 3px #1e293b12}
.team-name.winner{background:#dce9f7;border-color:#9bb8d7;color:#23486d;font-weight:750}.team-name.loser{background:#e5e8ed;border-color:#d5dae2;color:#929aa7}.score{flex:0 0 28px;text-align:center;font-size:14px;font-weight:800;color:#34465e}.score.winner{color:#23486d}.score.loser{color:#9aa2ae}
.connectors{position:absolute;left:0;top:36px;width:100%;height:calc(100% - 36px);z-index:1;overflow:visible;pointer-events:none}.connectors path{fill:none;stroke:#71839a;stroke-width:2;stroke-linecap:round;stroke-linejoin:round}
.third-title{position:absolute;top:76%;left:8px;width:194px;text-align:center;color:#62738b;font-size:12px;font-weight:700;letter-spacing:.5px}.match.third-place{top:87%!important}.champion{margin:25px auto 0;padding:14px 22px;max-width:440px;text-align:center;border-radius:11px;background:#dce9f7;border:1px solid #9bb8d7;color:#23486d;font-weight:750;font-size:16px}
</style></head><body><h2>СЕТКА ПЛЕЙ-ОФФ</h2><div class="bracket-scroll"><div class="bracket">
)HTML";

    // Стрелки соединяют две игры предыдущего раунда со следующей игрой.
    html += "<svg class='connectors' viewBox='0 0 " + std::to_string(canvasWidth) + " " + std::to_string(canvasHeight - 36) + "' preserveAspectRatio='none'><defs><marker id='arrow' markerWidth='8' markerHeight='8' refX='6' refY='3' orient='auto' markerUnits='strokeWidth'><path d='M0,0 L0,6 L6,3 z' fill='#71839a'/></marker></defs>";
    for (size_t r = 0; r + 1 < rounds.size(); ++r) {
        const size_t sourceCount = rounds[r].size();
        const size_t targetCount = rounds[r + 1].size();
        const int x1 = static_cast<int>(r) * columnWidth + connectorStart;
        const int x2 = static_cast<int>(r + 1) * columnWidth + cardLeft - 5;
        const int xm = static_cast<int>(r) * columnWidth + connectorMiddle;
        for (size_t target = 0; target < targetCount; ++target) {
            const size_t first = target * 2;
            const size_t second = first + 1;
            const double y1 = static_cast<double>(canvasHeight - 36) * (first + 0.5) / sourceCount;
            const double y2 = static_cast<double>(canvasHeight - 36) * (second + 0.5) / sourceCount;
            const double yt = static_cast<double>(canvasHeight - 36) * (target + 0.5) / targetCount;
            html += "<path d='M" + std::to_string(x1) + " " + std::to_string(y1) + " H" + std::to_string(xm) + " V" + std::to_string(yt) + "'/><path d='M" + std::to_string(x1) + " " + std::to_string(y2) + " H" + std::to_string(xm) + " V" + std::to_string(yt) + " H" + std::to_string(x2) + "' marker-end='url(#arrow)'/>";
        }
    }
    // Проигравшие полуфиналов также направляются к матчу за третье место.
    if (hasThirdPlace && rounds.size() >= 2) {
        const size_t semiRound = rounds.size() - 2;
        const int x1 = static_cast<int>(semiRound) * columnWidth + connectorStart;
        const int x2 = static_cast<int>(semiRound + 1) * columnWidth + cardLeft - 5;
        const int xm = static_cast<int>(semiRound) * columnWidth + connectorMiddle;
        const size_t sourceCount = rounds[semiRound].size();
        const double thirdY = static_cast<double>(canvasHeight - 36) * 0.87;
        for (size_t i = 0; i < sourceCount; ++i) {
            const double sourceY = static_cast<double>(canvasHeight - 36) * (i + 0.5) / sourceCount;
            html += "<path d='M" + std::to_string(x1) + " " + std::to_string(sourceY) + " H" + std::to_string(xm) + " V" + std::to_string(thirdY) + " H" + std::to_string(x2) + "' marker-end='url(#arrow)'/>";
        }
    }
    html += "</svg>";

    auto teamRow = [&](const Result& m, const std::shared_ptr<Team>& team, int score) {
        const bool won = team == m.winner;
        const std::string state = won ? "winner" : "loser";
        return std::string("<div class='team-row'><div class='team-name ") + state + "'>" + esc(team->getName()) + "</div><div class='score " + state + "'>" + std::to_string(score) + "</div></div>";
    };
    for (size_t r = 0; r < rounds.size(); ++r) {
        const size_t nameIndex = std::min<size_t>(4 - rounds.size() + r, 3);
        html += "<div class='round'><div class='round-title'>" + roundNames[nameIndex] + "</div><div class='round-body'>";
        for (size_t i = 0; i < rounds[r].size(); ++i) {
            const double center = 100.0 * (i + 0.5) / rounds[r].size();
            const auto& m = rounds[r][i];
            html += "<div class='match' style='top:" + std::to_string(center) + "%'>" + teamRow(m, m.a, m.sa) + teamRow(m, m.b, m.sb) + "</div>";
        }
        if (r + 1 == rounds.size() && hasThirdPlace) {
            auto thirdRow = [&](const std::shared_ptr<Team>& t, int score) {
                const bool won = t == thirdPlace.winner;
                const std::string state = won ? "winner" : "loser";
                return std::string("<div class='team-row'><div class='team-name ") + state + "'>" + esc(t->getName()) + "</div><div class='score " + state + "'>" + std::to_string(score) + "</div></div>";
            };
            html += "<div class='third-title'>ЗА 3-Е МЕСТО</div><div class='match third-place'>" + thirdRow(thirdPlace.a, thirdPlace.sa) + thirdRow(thirdPlace.b, thirdPlace.sb) + "</div>";
        }
        html += "</div></div>";
    }
    html += "</div></div>";
    html += "<div class='champion'>ПОБЕДИТЕЛЬ: " + esc(champion->getName()) + "</div></body></html>";
    playoffBracketHtml[sport]=html;
    tourStates[sport]=TournamentState::PlayoffDone;
}

void ClubManager::resetTournament(const std::string& sport) {
    tourStates[sport] = TournamentState::None;
    matchHistory[sport].clear();
    playoffBracketHtml[sport].clear();
    playoffRoundsDisplay[sport].clear();
    thirdPlaceDisplay.erase(sport);
    hasThirdPlaceDisplay[sport] = false;
    auto it = teamsBySport.find(sport);
    if (it != teamsBySport.end()) {
        for (auto& t : it->second) t->resetStats();
    }
}

std::string ClubManager::getResultsLog(const std::string& sport) const {
    std::string res = "=== РЕЗУЛЬТАТЫ ===\n\n";
    auto histIt = matchHistory.find(sport);
    if (histIt != matchHistory.end()) {
        for (const auto& match : histIt->second) res += match + "\n";
    }
    res += "\n=== ТУРНИРНАЯ ТАБЛИЦА ===\n";
    auto it = teamsBySport.find(sport);
    if (it != teamsBySport.end()) {
        for (auto& t : it->second) {
            res += t->getName() + " | Очки: " + std::to_string(t->getPoints()) + "\n";
        }
    }
    return res;
}

// НОВЫЙ МЕТОД ДЛЯ ГЕНЕРАЦИИ HTML-СЕТКИ
std::string ClubManager::getPlayoffBracketHTML(const std::string& sport) const {
    auto it = playoffBracketHtml.find(sport);
    if (it == playoffBracketHtml.end() || it->second.empty()) {
        return "<html><body><h3>Сначала запустите симуляцию плей-офф</h3></body></html>";
    }
    return it->second;
}

std::vector<std::vector<PlayoffMatchDisplay>> ClubManager::getPlayoffRoundsDisplay(const std::string& sport) const {
    auto it = playoffRoundsDisplay.find(sport);
    return it == playoffRoundsDisplay.end() ? std::vector<std::vector<PlayoffMatchDisplay>>() : it->second;
}

bool ClubManager::getThirdPlaceDisplay(const std::string& sport, PlayoffMatchDisplay& match) const {
    auto has = hasThirdPlaceDisplay.find(sport);
    auto it = thirdPlaceDisplay.find(sport);
    if (has == hasThirdPlaceDisplay.end() || !has->second || it == thirdPlaceDisplay.end()) return false;
    match = it->second;
    return true;
}

std::vector<std::shared_ptr<Team>> ClubManager::getTeams(const std::string& sport) const {
    auto it = teamsBySport.find(sport);
    if (it != teamsBySport.end()) return it->second;
    return {};
}

TournamentState ClubManager::getState(const std::string& sport) const {
    auto it = tourStates.find(sport);
    if (it != tourStates.end()) return it->second;
    return TournamentState::None;
}
bool ClubManager::hasTournament(const std::string& sport) const { auto it=activeTournaments.find(sport); return it!=activeTournaments.end() && it->second; }

int ClubManager::getTournamentTeamCount(const std::string& sport) const { auto it=tournamentTeamCounts.find(sport); return it==tournamentTeamCounts.end()?0:it->second; }
