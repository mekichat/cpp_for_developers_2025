#pragma once
#include "Person.hpp"
#include "Card.hpp"
#include "Floor.hpp"
#include <vector>
#include <unordered_map>
#include <optional>


class User : public Person {
public:
    Card* card = nullptr;   
    std::string tempCardId;  // Temporary field for JSON linking

    enum class UserState { Menu, ListFloors, AccessFloors, ShowInfo, EditInfo, Logout };

    struct UserInfoType{
        UserState uState;
        User* user;
    };

    static void userAndFloorInfo(std::vector<User> users, std::vector<Floor> floors);
    static void userHandle(std::vector<User>& users, std::vector<Floor>& floors);
    static UserInfoType listAvailableFloors(UserInfoType userInfo, std::vector<Floor>& floors);    
    static UserInfoType showUserInfo(User* user);
    static UserInfoType editUserInfo(User* user);
    static std::optional<UserInfoType> userMenu(std::vector<User>& users, UserState nextState);
    static std::optional<UserInfoType> attemptFloorAccess(UserInfoType userInfoType, std::vector<Floor>& floors);     
      
    User() = default;
    User(const std::string& id_,
         const std::string& name_,
         const std::string& email_,
         const std::string& phone_,
         Card* card_) :
         Person(id_, name_, email_, phone_), card(card_) {
        if (card_ == nullptr) {
            throw std::invalid_argument("User must have a card");
        }
        card_->owner = this;
    }
};

