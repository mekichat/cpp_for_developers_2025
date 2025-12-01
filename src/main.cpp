#include <iostream>
#include <vector>
#include <optional>
#include <unordered_map>
#include <stdexcept>
#include "Card.hpp"
#include "Person.hpp"
#include "User.hpp"
#include "Admin.hpp"
#include "Floor.hpp"
#include "PersistenceUtil.hpp"
#include "Serialization.hpp"
#include "Linker.hpp"


//void setColor(int colorCode);
void secureCardSystem(std::vector<User>& users, std::vector<Admin>& admins, std::vector<Floor>& floors, 
                      std::unordered_map<std::string, std::unique_ptr<Card>>& cardMap);

int main() {    
    
    try {
        
        auto data = PersistenceUtil::loadData(    
            "data/users.json",
            "data/admins.json",
            "data/floors.json"
        );

         // Load Cards to CardMap
        auto cardMap = PersistenceUtil::loadCardMap("data/cards.json");

         // Link Users with Card
        auto userMap  = Linker::linkUserToCards(cardMap, data.users);

         // Link Admins with Card
        auto adminMap = Linker::linkAdminToCards(cardMap, data.admins);

         // Link Card owners via tempOwnerId  
        Linker::linkCardToOwners(cardMap, userMap, adminMap);

        secureCardSystem(data.users, data.admins, data.floors, cardMap);

        PersistenceUtil::saveCardMap("data/cards.json", cardMap);
        PersistenceUtil::saveList("data/users.json",  data.users);
        PersistenceUtil::saveList("data/admins.json", data.admins);
        PersistenceUtil::saveList("data/floors.json", data.floors);
        
        
       

    } catch (const std::exception& ex) {
        std::cerr << "Fatal error: " << ex.what() << std::endl;
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

void secureCardSystem(std::vector<User>& users, std::vector<Admin>& admins, std::vector<Floor>& floors, 
                      std::unordered_map<std::string, std::unique_ptr<Card>>& cardMap){
    int userInput;
    
    do {

        PersistenceUtil::setColor(12);  // red
        std::cout<<"====================== SECURE CARD SYSTEM ======================="<<std::endl;
        std::cout<<"[1] User "<<std::endl;
        std::cout<<"[2] Admin "<<std::endl;
        std::cout<<"[0] Exit "<<std::endl;
        std::cout<<">"<<std::endl;
        std::cin>>userInput;
        std::cout<<"User Input with choice: "<< userInput << std::endl;
        PersistenceUtil::setColor(7);   // reset to default (grey/white)
          
        if (userInput == 1){
            PersistenceUtil::setColor(10);  // green           
            std::cout << "User mode selected.\n";
            User::userHandle(users, floors);
        }
        else if(userInput == 2){
            PersistenceUtil::setColor(10);  // green   
            std::cout << "Admin mode selected.\n";
            Admin::adminHandle(users, admins, floors, cardMap);
        }
        else if (userInput == 0){
            PersistenceUtil::setColor(6);  // yellow              
            std::cout << "Exiting system...\n";
        }
        else{
            PersistenceUtil::setColor(6);  // yellow   
            std::cout << "Invalid input. Please provide valid input either 0, 1 or 2\n";
        }
        
        PersistenceUtil::setColor(7);   // reset to default (grey/white)
    }while (userInput != 0); 
}

