#pragma once
#include <vector>
#include <string>

class OperationLog {
    std::vector<std::string> logs;
public:
    void addLog(const std::string& msg);
    std::vector<std::string> getLogs() const;
};