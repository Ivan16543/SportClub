#include "Athlete.h"

// Внимание: В этой версии все методы Athlete реализованы прямо в заголовочном файле (inline).
// Этот файл нужен только для того, чтобы CMake не ругался на его отсутствие в списке.
// Если вы хотите вынести реализацию сюда, раскомментируйте код ниже:

// Athlete::Athlete(std::string n, std::string s, std::string team) 
//     : name(n), sport(s), teamName(team), rating(0), bestTime(999.9) {}
// 
// std::string Athlete::getName() const { return name; }
// std::string Athlete::getSport() const { return sport; }
// std::string Athlete::getTeam() const { return teamName; }
// int Athlete::getRating() const { return rating; }
// double Athlete::getBestTime() const { return bestTime; }
// void Athlete::addRating(int r) { rating += r; }
// void Athlete::setBestTime(double t) { if (t < bestTime) bestTime = t; }