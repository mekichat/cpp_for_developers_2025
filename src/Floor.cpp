#include "Floor.hpp"

void Floor::logAccess(const std::string& personId, bool granted, 
               std::vector<AccessLogEntry>& accessHistory) {
               auto now = std::chrono::system_clock::now();        
               accessHistory.push_back({now, personId, granted});        
    }