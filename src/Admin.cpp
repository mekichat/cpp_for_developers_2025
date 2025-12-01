#include <unordered_map>
#include "Card.hpp"
#include "Admin.hpp"
#include "PersistenceUtil.hpp"
#include <iostream>


void Admin::validatePassword(const std::string& pw) {
        static std::regex pat(R"((?=.*[a-z])(?=.*[A-Z])(?=.*\d)(?=.*\W).{8,})");
        if (!std::regex_match(pw, pat)) {
            throw std::invalid_argument("Invalid password");
        }
}

Admin::AdminState Admin::createUser(std::vector<User>& users, std::unordered_map<std::string, std::unique_ptr<Card>>& cardMap) {
     
    std::string id, name, email, phone;

    // Ensure any leftover newline is consumed before prompting
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    // Read user fields
    std::cout << "Enter new user ID: ";
    if (!std::getline(std::cin, id)) {
        // check for failure (e.g. EOF)
        std::cerr << "Input error reading ID\n";
        return AdminState::Logout;
    }

    std::cout << "Enter name: ";
    if (!std::getline(std::cin, name)) {
        std::cerr << "Input error reading name\n";
        return AdminState::Logout;
    }

    std::cout << "Enter email: ";
    if (!std::getline(std::cin, email)) {
        std::cerr << "Input error reading email\n";
        return AdminState::Logout;
    }

    std::cout << "Enter phone: ";
    if (!std::getline(std::cin, phone)) {
        std::cerr << "Input error reading phone\n";
        return AdminState::Logout;
    }

    AdminState nextState;

    try {
        //Create user and validate email + phone
        User newUser;
        newUser.id = id;
        newUser.name = name;
        newUser.email = email;
        newUser.phone = phone;
        
        newUser.validateEmail(email);
        newUser.validatePhone(phone);

         // Now create the card
        std::string cid, cLevel;
        std::cout << "Enter card ID: ";
        if (!std::getline(std::cin, cid)) {
            std::cerr << "Input error reading card ID\n";
            return AdminState::Logout;
        }

        std::cout << "Enter card clearance level: ";
        if (!std::getline(std::cin, cLevel)) {
            std::cerr << "Input error reading card level\n";
            return AdminState::Logout;
        }
        
        // Create and own the card
        auto cardPtr = std::make_unique<Card>();
        cardPtr->id = cid;
        cardPtr->clearanceLevel = std::stoi(cLevel);
        cardPtr->tempOwnerId = id;

        // Insert into map (transfers ownership)
        cardMap[cid] = std::move(cardPtr);
        
        //set card reference (by ID)
        newUser.tempCardId = cid;  // link by ID for JSON

        // Now link the user to the card immediately:
        newUser.card = cardMap[cid].get();

        users.push_back(std::move(newUser));

        std::cout << "User and card created.\n";

        nextState = AdminState::Menu;

        return AdminState::Menu;       
        
    }
    catch (const std::exception& ex) {
        std::cerr << "User creation failed: " << ex.what() << "\n";
       nextState = AdminState::Logout;
    }
    return nextState;
} 

void Admin::adminHandle(std::vector<User>& users, std::vector<Admin>& admins, std::vector<Floor>& floors, 
                        std::unordered_map<std::string, std::unique_ptr<Card>>& cardMap){   
    
    AdminState currentState = AdminState::Menu;
    AdminInfoType adminInfo;
    //***************************************************************** */
    std::string adminInput;
    std::cout<<std::endl;
    std::cout<<"=============== SECURE CARD SYSTEM ======================"<<std::endl;
    std::cout<<"*** Admin login ***"<<std::endl;
    std::cout<<"Enter employee id or name: ";
    std::cin >> adminInput;
    // Ensure any leftover newline is consumed before prompting
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout<<"Employee id or name is : "<< adminInput << std::endl;
    std::cout<<std::endl;

    // Admin* adminPtr = nullptr;
    // for (auto& a : admins) {
    //         if (a.id == adminInput || a.name == adminInput) { adminPtr = &a; break; }
    // }
    // if (adminPtr == nullptr) {
    //         std::cout << "Unknown admin.\n";
    //         return std::nullopt;  // indicate failure
    // }

    //***************************************************************** */
       
    do{
        switch (currentState) {
            case AdminState::Menu: {
                auto resultOpt = adminMenu(adminInput , admins, currentState);
                if (!resultOpt) {
                    // handle unknown admin case: maybe break loop or set state to logout
                    std::cout << "Login failed — returning to menu or exit.\n";
                    currentState = AdminState::Logout;
                    break;
                }
                // unwrap:
                adminInfo = *resultOpt;
                currentState = adminInfo.aState;
                //adminInfo = info;
                break;
            }
            case AdminState::ListFloors:                
                 adminInfo  = listAvailableFloors(adminInfo, floors);
                 currentState = adminInfo.aState;
                 break;
            case AdminState::AccessFloors:{
                auto resultOpt = attemptFloorAccess(floors);
                if (!resultOpt) {
                    // handle unknown floor case: maybe break loop or set state to logout
                    std::cout << "Login failed — returning to menu or exit.\n";
                    currentState = AdminState::Logout;
                    break;
                }
                // unwrap:
                AdminState aState = *resultOpt;
                currentState = aState;
                //userInfo = info;
                break;
            }                  
            case AdminState::ListUsers:
                 adminInfo = listAvailableUsers(adminInfo, users);
                 currentState = adminInfo.aState;
                break;
             case AdminState::AccessUsers:{
                 auto resultOpt = attemptUserAccess(users, cardMap);
                 if (!resultOpt) {
                    // handle unknown user case: maybe break loop or set state to logout
                    std::cout << "Login failed — returning to menu or exit.\n";
                    currentState = AdminState::Logout;
                    break;
                }
                // unwrap:
                AdminState aState = *resultOpt;
                currentState = aState;
                 break;
            }
                 //Create a new user - also needs to create a card for the user
            case AdminState::CreateUsers:                 
                 currentState = createUser(users, cardMap);
                 break;
            case AdminState::Logout:
                 currentState = AdminState::Logout;
                 break;
            default:
                 currentState = AdminState::Menu;
                 break;
        }
    }while(currentState != AdminState::Logout);    
}

std::optional<Admin::AdminInfoType> Admin::adminMenu(std::string adminInput, std::vector<Admin>& admins, AdminState state){    
    // std::string adminInput;
    // std::cout<<std::endl;
    // std::cout<<"=============== SECURE CARD SYSTEM ======================"<<std::endl;
    // std::cout<<"*** Admin login ***"<<std::endl;
    // std::cout<<"Enter employee id or name: ";
    // std::cin >> adminInput;
    // // Ensure any leftover newline is consumed before prompting
    // std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    // std::cout<<"Employee id or name is : "<< adminInput << std::endl;
    // std::cout<<std::endl;

    Admin* adminPtr = nullptr;
    for (auto& a : admins) {
            if (a.id == adminInput || a.name == adminInput) { adminPtr = &a; break; }
    }
    if (adminPtr == nullptr) {
            std::cout << "Unknown admin.\n";
            return std::nullopt;  // indicate failure
    }
    
    PersistenceUtil::setColor(9);  // Bright Blue
    std::cout << "Please select one of the following admin operations\n";
    std::cout << "1: List all floors\n";
    std::cout << "2: Access Floor\n"; 
    std::cout << "3: List all users\n";
    std::cout << "4: Choose(Access) User\n";
    std::cout << "5: Create user\n";  
    std::cout << "6: Log out\n";
    std::cout<<std::endl;
    
    int choice;
    std::cin >> choice;
    
    AdminState nextState = state;

    switch (choice) {
        case 1: nextState = AdminState::ListFloors; break;
        case 2: nextState = AdminState::AccessFloors; break;
        case 3: nextState = AdminState::ListUsers; break;
        case 4: nextState = AdminState::AccessUsers; break; // then Change user or Delete user
        case 5: nextState = AdminState::CreateUsers; break;
        case 6: nextState = AdminState::Logout; break;
        default:
            std::cout << "Invalid choice\n";
            nextState = AdminState::Menu;
            break;
    }

    AdminInfoType adminInfo{ nextState, adminPtr };
    PersistenceUtil::setColor(7);   // reset to default (grey/white)
    
    return adminInfo;  // return by value
}

Admin::AdminInfoType Admin::listAvailableFloors(AdminInfoType adminInfoType, std::vector<Floor>& floors){
    std::cout << "Floors:\n";
    
    AdminState nextState;

    for (auto& f : floors) {        
        bool ok = adminInfoType.admin->card->canAccess(f.clearanceLevel);
        PersistenceUtil::setColor(5);  // Purple
        std::cout << "Floor ID: " << f.id
                  << " Name: " << f.name
                  << " (clearance required level: " << f.clearanceLevel << ")"
                  << " you " << (ok ? "CAN" : "CANNOT") << " access\n";
    }

    PersistenceUtil::setColor(9);  // Bright Blue
    std::cout <<"\n";
    std::cout <<"****************************************************************\n";
    std::cout << "Please select one of the following user operations\n";
    std::cout << "1: Want to access floors\n";
    std::cout << "2: Need to return back to main option\n";
    std::cout <<"\n";
    std::cout <<"******************************************************************\n";
    std::cout <<"\n";

    
    int choice;
    std::cin >> choice;
    // Ensure any leftover newline is consumed before prompting
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (choice == 1)        nextState = AdminState::AccessFloors;
    else if (choice == 2)   nextState = AdminState::Menu;
    else {
        std::cout << "Invalid choice\n";
        nextState = AdminState::Menu;
    }
    
    AdminInfoType adminInfo {nextState, adminInfoType.admin};
    PersistenceUtil::setColor(7);   // reset to default (grey/white)

    return adminInfo;
}

Admin::AdminInfoType Admin::listAvailableUsers(Admin::AdminInfoType adminInfoType, std::vector<User>& users) {
    std::cout << "Users:\n";
    
    AdminState nextState;

    for (auto& u : users) {     
        PersistenceUtil::setColor(5);  //Purple
        std::cout << " User ID: " << u.id
                  << " User Name: " << u.name
                  << " Email: " << u.email 
                  << " Phone: " << u.phone 
                  << " CardID: " << (u.card ? u.card->id : "none") 
                  << "\n";
    }
    PersistenceUtil::setColor(9);  // Bright Blue
    std::cout <<"\n";
    std::cout <<"****************************************************************\n";    
    std::cout << "Please select one of the following user operations\n";
    std::cout << "1: Want to access users\n";
    std::cout << "2: Need to return back to main option\n";
    std::cout <<"\n";
    std::cout <<"****************************************************************\n";
    std::cout <<"\n";
   

    
    int choice;
    std::cin >> choice;
    // Ensure any leftover newline is consumed before prompting
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (choice == 1)        nextState = AdminState::AccessUsers;
    else if (choice == 2)   nextState = AdminState::Menu;
    else {
        std::cout << "Invalid choice\n";
        nextState = AdminState::Menu;
    }
    
    AdminInfoType adminInfo {nextState, adminInfoType.admin};
    PersistenceUtil::setColor(7);   // reset to default (grey/white)

    return adminInfo;
}

std::optional<Admin::AdminState> Admin::attemptUserAccess(std::vector<User>& users, std::unordered_map<std::string, std::unique_ptr<Card>>& cardMap) {
    
    PersistenceUtil::setColor(9);  // Bright Blue
    std::cout <<"\n";
    std::cout <<"****************************************************************\n";
    std::cout << "Enter user id or user name to attempt access or delete: "; 
    std::string userInput;
    std::cin >> userInput;
    std::cout <<"****************************************************************\n";
    std::cout <<"\n";
    // Ensure any leftover newline is consumed before prompting
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    AdminState nextState;
    
    User* userPtr = nullptr;
    for (auto& u : users) {
        if (u.id == userInput || u.name == userInput) {
            userPtr = &u;
            break;
        }
    }
    if (userPtr == nullptr) {
        std::cout << "Unknown user name or user Id.\n";
        return std::nullopt;  // indicate failure
    }

    PersistenceUtil::setColor(14);  // Light Yellow
    std::cout <<"****************************************************************\n";
    std::cout << "User name: " << userPtr->name << " with ID : "<< userPtr->id <<"\n";
    std::cout << "1) Change user name \n";   
    std::cout << "2) Change user email \n";
    std::cout << "3) Change user phone number \n";
    std::cout << "4) Delete user name \n";
    std::cout << "5) Need to return back to user list\n";
    std::cout <<"****************************************************************\n";
    int c;
    std::cin >> c;
    // Ensure any leftover newline is consumed before prompting
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    switch (c)
    {
    case 1:
      {
        PersistenceUtil::setColor(1);  // Blue
        std::cout << "Enter new name (blank to keep): ";        
        std::string newName; 
        std::getline(std::cin, newName);
        if (!newName.empty()) {
            userPtr->name = newName;
        }
        if (!newName.empty()){
                userPtr->name = newName;
                std::cout << "User name is changed to : " << userPtr->name << "\n";
        }
        else{
                std::cout << "User name is not changed and Old name is kept: " << userPtr->name << "\n";
        } 
      }
    break;
    case 2:
      {
        PersistenceUtil::setColor(1);  // Blue
        std::cout << "Enter new email (blank to keep): ";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  
        std::string newEmail; 
        std::getline(std::cin, newEmail);
        if (!newEmail.empty()) {
            userPtr->email = newEmail;
            std::cout << "User email is changed to : " << userPtr->email << "\n";
        }
        else{
                std::cout << "User email is not changed and Old email is kept: " << userPtr->email<< "\n";
        } 
      }
    break;
    case 3:
      {
        PersistenceUtil::setColor(1);  // Blue
        std::cout << "Enter new phone (blank to keep): ";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  
        std::string newPhoneNumber; 
        std::getline(std::cin, newPhoneNumber);
        if (!newPhoneNumber.empty()) {
            userPtr->phone = newPhoneNumber;
            std::cout << "User phone is changed to : " << userPtr->phone << "\n";
        }
        else{
                std::cout << "User phone is not changed and Old number is kept: " << userPtr->phone<< "\n";
        }
      }
    break;
    case 4:     
        deleteUser(users, userPtr->id, cardMap); 
    break;
    case 5:
        nextState = AdminState::ListUsers;
        break;
      default:
        std::cout << "Invalid choice\n";
        nextState = AdminState::ListUsers;
        break;
    }
    
    nextState = AdminState::ListUsers;
    PersistenceUtil::setColor(7);   // reset to default (grey/white)

    return nextState; 
}
 
std::optional<Admin::AdminState> Admin::attemptFloorAccess(std::vector<Floor>& floors) {
    
    PersistenceUtil::setColor(1);  // Blue
    std::cout <<"\n";
    std::cout <<"***************************************************************\n";
    std::cout << "Enter floor id to attempt access: "; 
    std::string floorid;
    std::cin >> floorid;
    // Ensure any leftover newline is consumed before prompting
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout <<"\n";
    std::cout <<"****************************************************************\n";
    

    AdminState nextState;

    Floor* floorPtr = nullptr;
    for (auto& f : floors) {
         if (f.id == floorid) { 
            floorPtr = &f; 
            break; 
        }
    }
    if (floorPtr == nullptr) {
        std::cout << "Unknown floor.\n";
        return std::nullopt;  // indicate failure
    }
   
    PersistenceUtil::setColor(6);  // Yellow
    std::cout <<"\n";
    std::cout <<"***********************************************************\n";
    std::cout << "Floor: " << floorPtr->name << "\n";
    std::cout << "1) View access history\n";
    std::cout << "2) Change name\n";
    std::cout << "3) Change clearance\n";
    std::cout << "4) Need to return back to Main menu\n";
    int c;
    std::cin >> c; 
    // Ensure any leftover newline is consumed before prompting
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  
    std::cout <<"***********************************************************\n";
    std::cout <<"\n";

    switch (c) {
      case 1:
        // list access history (assuming floor.history exists)
        Admin::printAccessHistory(*floorPtr);
        break;
      case 2:
        {
          PersistenceUtil::setColor(5);  // Purple
          std::cout <<"**************************************************************\n";
          std::string newName;
          std::cout << "Current name: " << floorPtr->name << "\n";
          std::cout << "Enter new name (blank to keep): ";         
          std::getline(std::cin, newName);                
          std::cout <<"**************************************************************\n";
          std::cout <<"\n";
          if (!newName.empty()){
             floorPtr->name = newName;
             std::cout << "Floor name is changed to : " << floorPtr->name << "\n";
          }
          else{
            std::cout << "Floor name is not changed and Old name is kept: " << floorPtr->name << "\n";
          }
        }
        break;
      case 3:
        {
          PersistenceUtil::setColor(5);  // Purple
          std::string newClearance;
          std::cout << "Current clearance level: " << floorPtr->clearanceLevel << "\n";
          std::cout << "Enter new clearance level (or blank to keep): ";        
          std::getline(std::cin, newClearance);
          if (!newClearance.empty()) {
             try {
                    floorPtr->clearanceLevel = std::stoi(newClearance);
                    std::cout << "Floor Clearance is changed to : " << floorPtr->clearanceLevel << "\n";
             } catch (...) {
                    std::cout << "Invalid number. Keeping old clearance level .\n";
             }
          }
        }
        break;
      case 4:
        nextState = AdminState::Menu;
        break;
      default:
        std::cout << "Invalid choice\n";
        nextState = AdminState::Menu;
        break;
    }

    nextState = AdminState::Menu;
    PersistenceUtil::setColor(7);   // reset to default (grey/white)

    return nextState; 
}

// Helper: convert time_point to string
std::string Admin::timePointToString(const std::chrono::system_clock::time_point &tp) {
    std::time_t tt = std::chrono::system_clock::to_time_t(tp);  // convert to time_t  
    std::tm *tm_ptr = std::localtime(&tt);  
    std::ostringstream oss;
    oss << std::put_time(tm_ptr, "%Y-%m-%d %H:%M:%S");  // format YYYY-MM-DD HH:MM:SS  
    return oss.str();
}

// Function to print the history
void Admin::printAccessHistory(const Floor &floor) {   
    PersistenceUtil::setColor(2);   // Green
    std::cout << "Printing access history for floor " << floor.id << " (" << floor.name << "):\n";
    if (floor.accessHistory.empty()) {
        std::cout << "(No access history)\n";
        return;
    }
    PersistenceUtil::setColor(5);   // Purple
    std::cout << "\n";
    std::cout << "Access log:\n";
    for (const auto &entry : floor.accessHistory) {
        std::string ts = timePointToString(entry.timestamp);
        std::cout << ts 
                  << " | Person: " << entry.personId
                  << " | Access: " << (entry.accessGranted ? "GRANTED" : "DENIED")
                  << "\n";
    }

    PersistenceUtil::setColor(7);   // reset to default (grey/white)
}

void Admin::deleteUser(std::vector<User>& users, const std::string& userId, std::unordered_map<std::string, std::unique_ptr<Card>>& cardMap) {
    auto it = std::find_if(users.begin(), users.end(), 
                           [&](const User& u){ return u.id == userId; });
    if (it == users.end()) {
        std::cout << "User not found.\n";
        return;
    }
    User& user = *it;
    if (!user.tempCardId.empty()) {       
        auto cardId = cardMap.find(user.tempCardId);
        if(cardId != cardMap.end()){
             PersistenceUtil::setColor(11);   // Light Aqua
             std::cout << "Deleting associated card id: " << cardId->first << "\n";
              // Erase will destroy the unique_ptr => delete the Card
             cardMap.erase(cardId);
        }
        else {
            std::cout << "Warning: Card id " << user.tempCardId << " not found in map.\n";
        }
       
    }

    users.erase(it);
    std::cout << "User deleted.\n";
    PersistenceUtil::setColor(7);   // reset to default (grey/white)
}

