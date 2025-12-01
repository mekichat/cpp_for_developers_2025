#pragma once
#include <string>
#include <stdexcept>
#include <unordered_map>
#include <vector>
#include <iostream>
#include <memory>


class Person;  // forward
class User;
class Admin;

class Card {
public:
    std::string id;
    int clearanceLevel = 0;

    Person* owner = nullptr; // Not serialized    
    std::string tempOwnerId; // Temporary field for JSON linking  

    
    Card() = default;
    Card(const std::string& id_, int level) : id(id_), clearanceLevel(level) {
        if (id_.empty()) {
            throw std::invalid_argument("Card id must not be empty");
        }
    }

    bool canAccess(int floorClearance) const {
        return clearanceLevel >= floorClearance;
    }
      
    static std::unordered_map<std::string, std::unique_ptr<Card>> buildCardMapFromVector(const std::vector<Card>& cards);     
        
};
