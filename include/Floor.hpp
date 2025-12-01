#pragma once
#include <string>
#include <vector>
#include <chrono>
#include <iostream>

struct AccessLogEntry {
    std::chrono::system_clock::time_point timestamp;
    std::string personId;
    bool accessGranted;
};

class Floor {
public:
    std::string id;
    std::string name;
    int clearanceLevel = 0;
    std::vector<AccessLogEntry> accessHistory;  // Not saved to JSON

    Floor() = default;
    Floor(const std::string& id_,
          const std::string& name_,
          int lvl) :
        id(id_), name(name_), clearanceLevel(lvl) {
        if (id_.empty() || name_.empty()) {
            throw std::invalid_argument("Floor id/name must not be empty");
        }
    }

    static void logAccess(const std::string& personId, bool granted, 
                          std::vector<AccessLogEntry>& accessHistory);
    
};

