#include "OperationLog.h"
void OperationLog::addLog(const std::string& msg) { logs.push_back(msg); }
std::vector<std::string> OperationLog::getLogs() const { return logs; }