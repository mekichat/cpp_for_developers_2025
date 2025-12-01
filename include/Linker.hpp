#pragma once
#include <string>
#include <vector>
#include <chrono>
#include <iostream>
#include <unordered_map>
#include "Card.hpp"
#include "User.hpp"
#include "Admin.hpp"

class Linker {
public:
    
    static std::unordered_map<std::string, User*> linkUserToCards(std::unordered_map<std::string, std::unique_ptr<Card>>& cardMap,
                                                                  std::vector<User>& users);
    static std::unordered_map<std::string, Admin*> linkAdminToCards(std::unordered_map<std::string, std::unique_ptr<Card>>& cardMap,
                                                                    std::vector<Admin>& admins); 
    static void linkCardToOwners(std::unordered_map<std::string, std::unique_ptr<Card>>& cardMap,
                                 const std::unordered_map<std::string, User*>& userMap,
                                 const std::unordered_map<std::string, Admin*>& adminMap);
                                 
    Linker() = default;
};