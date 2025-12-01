#include <unordered_map>
#include "Card.hpp"
#include "User.hpp"
#include <iostream>


User::UserInfoType User::showUserInfo(User* user) {
    std::cout << "Name : " << user->name << "\n";
    std::cout << "Email: " << user->email << "\n";
    std::cout << "Phone: " << user->phone << "\n";
    std::cout << "Card ID           : " << user->card->id << "\n";
    std::cout << "Card clearance level: " << user->card->clearanceLevel << "\n";

    std::cout << "\n";
    std::cout << "Please select one of the following user operations\n";
    std::cout << "1: Edit personal information\n";
    std::cout << "2: Need to return back to main option\n";

    UserState nextState;

    // Ensure any leftover newline is consumed before prompting
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  
    int choice;
    std::cin >> choice;

    if (choice == 1)        nextState = UserState::EditInfo;
    else if (choice == 2)   nextState = UserState::Menu;
    else {
        std::cout << "Invalid choice\n";
        nextState = UserState::Menu;
    }
    
    UserInfoType userInfo {nextState, user};

    return userInfo;
}

User::UserInfoType User::editUserInfo(User* user) {
     // Ensure any leftover newline is consumed before prompting
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // flush
    std::cout << "Enter new name (blank = keep): ";
    std::string newName;
    std::getline(std::cin, newName);
    if (!newName.empty()) user->name = newName;      
 
    std::cout << "Enter new email (blank = keep): ";
    std::string newEmail;
    std::getline(std::cin, newEmail);
    if (!newEmail.empty()) {

        try {
            Person::validateEmail(newEmail);
            user->email = newEmail;
        }
        catch (const std::exception& ex) {
            std::cerr << "Modifying User email failed: " << ex.what() << "\n";            
        }
    } 
  
    std::cout << "Enter new phone (blank = keep): ";
    std::string newPhone;
    std::getline(std::cin, newPhone);
    if (!newPhone.empty()) {

        try {
            Person::validatePhone(newPhone);
            user->phone = newPhone;
        }
        catch (const std::exception& ex) {
            std::cerr << "Modifying User phone failed: " << ex.what() << "\n";            
        }
    } 

    std::cout << "\n";
    std::cout << "Please select one of the following user operations\n";
    std::cout << "1: Show personal information\n";
    std::cout << "2: Keep on editing personal information\n";
    std::cout << "3: Need to return back to main option\n";

    UserState nextState;
    // Ensure any leftover newline is consumed before prompting
    //std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  
    int choice;
    std::cin >> choice;
    if (choice == 1)        nextState = UserState::ShowInfo;
    else if (choice == 2)   nextState = UserState::EditInfo;
    else if (choice == 3)   nextState = UserState::Menu;
    else {
        std::cout << "Invalid choice\n";
        nextState = UserState::Menu;
    }
    
    UserInfoType userInfo {nextState, user};


    return userInfo;

}

std::optional<User::UserInfoType> User::userMenu(std::vector<User>& users, UserState state){
    
    std::string userInput;
    std::cout<<std::endl;
    std::cout<<"=============== SECURE CARD SYSTEM ======================"<<std::endl;
    std::cout<<"*** User login ***"<<std::endl;
    std::cout<<"Enter employee id or name: ";
    // Ensure any leftover newline is consumed before prompting
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin >> userInput;
    std::cout<<"Employee id or name is : "<< userInput << std::endl;
    std::cout<<std::endl;

    User* userPtr = nullptr;
    for (auto& u : users) {
            if (u.id == userInput || u.name == userInput) { userPtr = &u; break; }
    }
    if (userPtr == nullptr) {
            std::cout << "Unknown user.\n";
            return std::nullopt;  // indicate failure
    }       

    std::cout << "\n";
    std::cout << "Please select one of the following user operations\n";
    std::cout << "1: List all floors\n";
    std::cout << "2: Access Floor\n";
    std::cout << "3: Show personal information\n";
    std::cout << "4: Edit personal information\n";
    std::cout << "5: Log out\n";
    std::cout<<std::endl;

    // Ensure any leftover newline is consumed before prompting
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    int choice;
    std::cin >> choice;

    UserState nextState = state;
    

    switch (choice) {
        case 1: nextState = UserState::ListFloors; break;
        case 2: nextState = UserState::AccessFloors; break;
        case 3: nextState = UserState::ShowInfo; break;
        case 4: nextState = UserState::EditInfo; break;
        case 5: nextState = UserState::Logout; break;
        default:
            std::cout << "Invalid choice\n";
            nextState = UserState::Menu;
            break;
    }

    UserInfoType userInfo{ nextState, userPtr };
    
    return userInfo;
}

User::UserInfoType  User::listAvailableFloors(UserInfoType userInfoType, std::vector<Floor>& floors) {
    
    UserState nextState;

    for (auto& f : floors) {        
        bool ok = userInfoType.user->card->canAccess(f.clearanceLevel);
        std::cout << "Floor ID: " << f.id
                  << " Name: " << f.name
                  << " (clearance required level: " << f.clearanceLevel << ")"
                  << " you " << (ok ? "CAN" : "CANNOT") << " access\n";
    }

    std::cout << "\n";
    std::cout << "Please select one of the following user operations\n";
    std::cout << "1: Want to access floors\n";
    std::cout << "2: Need to return back to main option\n";

    // Ensure any leftover newline is consumed before prompting
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  
    int choice;
    std::cin >> choice;
    if (choice == 1)        nextState = UserState::AccessFloors;
    else if (choice == 2)   nextState = UserState::Menu;
    else {
        std::cout << "Invalid choice\n";
        nextState = UserState::Menu;
    }
    
    UserInfoType userInfo {nextState, userInfoType.user};

    return userInfo;
}

std::optional<User::UserInfoType> User::attemptFloorAccess(UserInfoType userInfoType, std::vector<Floor>& floors) {
    
    std::cout << "Enter floor id to attempt access:\n";
    // Ensure any leftover newline is consumed before prompting
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::string floorid;
    std::cin >> floorid;
    
    Floor* floorPtr = nullptr;
    for (auto& f : floors) {
         if (f.id == floorid) { floorPtr = &f; break; }
    }
    if (floorPtr == nullptr) {
        std::cout << "Unknown floor.\n";
        return std::nullopt;  // indicate failure
    }
    
    bool granted = userInfoType.user->card->canAccess(floorPtr->clearanceLevel);
    floorPtr->logAccess(userInfoType.user->id, granted, floorPtr->accessHistory);
    std::cout << " (clearance required level: " << floorPtr->clearanceLevel << ")"
              << " you " << (granted ? "CAN" : "CANNOT") << " access the floor\n";
    
    for (auto& a : floorPtr->accessHistory){ 
        auto tt = std::chrono::system_clock::to_time_t(a.timestamp);
        std::tm *tm = std::localtime(&tt);
        std::cout << "timestamp: " 
                << std::put_time(tm, "%Y-%m-%d %H:%M:%S") 
                << " Person: " << a.personId 
                << " Access: " << (a.accessGranted ? "granted" : "denied")
                << " To Floor: " << floorPtr->name 
                << std::endl;
    }
    
    UserState nextState;
    // Ensure any leftover newline is consumed before prompting
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "\n";
    std::cout << "Please select one of the following user operations\n";
    std::cout << "1: Want to access other floors\n";
    std::cout << "2: Need to return back to main option\n";
    
  
    int choice;
    std::cin >> choice;
    if (choice == 1)        nextState = UserState::AccessFloors;
    else if (choice == 2)   nextState = UserState::Menu;
    else {
        std::cout << "Invalid choice\n";
        nextState = UserState::Menu;
    }
    
    UserInfoType userInfo {nextState, userInfoType.user};

    return userInfo;
}

void User::userHandle(std::vector<User>& users, std::vector<Floor>& floors){   
    UserState currentState = UserState::Menu;
    UserInfoType userInfoType;
       
    do{
        switch (currentState) {
            case UserState::Menu: {
                auto resultOpt = userMenu(users, currentState);
                if (!resultOpt) {                   
                    std::cout << "Login failed => returning to menu or exit.\n";
                    currentState = UserState::Logout;
                    break;
                }
                
                userInfoType = *resultOpt;
                currentState = userInfoType.uState;               
                break;
            }
            case UserState::ListFloors:                
                 userInfoType  = listAvailableFloors(userInfoType, floors);
                 currentState = userInfoType.uState;
                 break;
            case UserState::AccessFloors:{
                auto resultOpt = attemptFloorAccess(userInfoType, floors);
                if (!resultOpt) {                   
                    std::cout << "Login failed => returning to menu or exit.\n";
                    currentState = UserState::Logout;
                    break;
                }                
                userInfoType = *resultOpt;
                currentState = userInfoType.uState;              
                break;
            }                  
            case UserState::ShowInfo:
                 userInfoType = showUserInfo(userInfoType.user);
                 currentState = userInfoType.uState;
                break;
            case UserState::EditInfo:
                 userInfoType = editUserInfo(userInfoType.user);
                 currentState = userInfoType.uState;
                 break;
            case UserState::Logout:
                 currentState = UserState::Logout;
                 break;
            default:
                 currentState = UserState::Menu;
                 break;
        }
    }while(currentState != UserState::Logout);    
}



