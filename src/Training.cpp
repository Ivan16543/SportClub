#include "Training.h"
Training::Training(std::string d, std::string loc) : date(d), location(loc) {}
void Training::setCoach(std::shared_ptr<Coach> c) { coach = c; }
void Training::setTeam(std::shared_ptr<Team> t) { team = t; }
std::string Training::getInfo() const { return date + " at " + location; }