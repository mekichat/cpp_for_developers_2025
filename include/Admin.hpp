#pragma once
#include "Person.hpp"
#include "Card.hpp"
#include "Floor.hpp"
#include "User.hpp"
#include <stdexcept>
#include <regex>
#include <unordered_map>
#include <vector>
#include <optional>

class PersistenceUtil;  // forward

class Admin : public Person {
public:
    std::string password;
    Card* card = nullptr;   
    std::string tempCardId;  // Temporary field for JSON linking

    enum class AdminState { Menu, ListFloors, AccessFloors, ListUsers, AccessUsers, CreateUsers, Logout };

    struct AdminInfoType{
            AdminState aState;
            Admin* admin;
    };
    
    Admin() = default;
    Admin(const std::string& id_,
          const std::string& name_,
          const std::string& email_,
          const std::string& phone_,
          const std::string& password_,
          Card* card_) :
        Person(id_, name_, email_, phone_), password(password_), card(card_) {
        validatePassword(password_);
        if (card_ == nullptr) {
            throw std::invalid_argument("Admin must have a card");
        }
        card_->owner = this;
    }

    static void validatePassword(const std::string& pw);
    static void printAccessHistory(const Floor &floor);
    static std::string timePointToString(const std::chrono::system_clock::time_point &tp);
    static std::optional<AdminInfoType> adminMenu(std::string adminInput, std::vector<Admin>& admins, AdminState nextState);
    static void adminHandle(std::vector<User>& users, std::vector<Admin>& admins, std::vector<Floor>& floors, 
                            std::unordered_map<std::string, std::unique_ptr<Card>>& cardMap);
    
      // admin operations
    static void listFloors();
    static void editFloor(const std::string& floorId);
    static void chooseUser(const std::string& userId);
    static void editUser(const std::string& userId);
    static std::optional<AdminState> attemptFloorAccess(std::vector<Floor>& floors);
    static AdminInfoType listAvailableUsers(AdminInfoType adminInfoType, std::vector<User>& users);
    static AdminInfoType listAvailableFloors(AdminInfoType adminInfo, std::vector<Floor>& floors);
    static AdminState createUser(std::vector<User>& users, std::unordered_map<std::string, std::unique_ptr<Card>>& cardMap);     
    static std::optional<AdminState> attemptUserAccess(std::vector<User>& users, std::unordered_map<std::string, std::unique_ptr<Card>>& cardMap);
    static void deleteUser(std::vector<User>& users, const std::string& userId, std::unordered_map<std::string, std::unique_ptr<Card>>& cardMap); 
};
