#include "Linker.hpp"
#include <iostream>

// ============================================================
// 1. Link Users → Cards
// ============================================================
std::unordered_map<std::string, User*>
Linker::linkUserToCards(std::unordered_map<std::string, std::unique_ptr<Card>>& cardMap, std::vector<User>& users)
{
    std::unordered_map<std::string, User*> userMap;

    for (auto& u : users) {
        userMap[u.id] = &u;

        if (u.tempCardId.empty()) {
            std::cerr << "[WARNING] User " << u.id
                      << " has no cardId in JSON.\n";
            continue;
        }

        auto it = cardMap.find(u.tempCardId);
        if (it == cardMap.end()) {
            std::cerr << "[ERROR] User " << u.id
                      << " refers to missing Card ID: " << u.tempCardId << "\n";
            continue;
        }

        Card* card = it->second.get();  // get raw pointer from unique_ptr

        // Check if card is already assigned
        if (card->owner != nullptr) {
            std::cerr << "[ERROR] Card " << card->id
                      << " is already assigned to someone else!\n";
            continue;
        }

        u.card = card;
        card->owner = &u;
    }

    return userMap;
}


// ============================================================
// 2. Link Admins → Cards
// ============================================================
std::unordered_map<std::string, Admin*>
Linker::linkAdminToCards(std::unordered_map<std::string, std::unique_ptr<Card>>& cardMap, std::vector<Admin>& admins)
{
    std::unordered_map<std::string, Admin*> adminMap;

    for (auto& a : admins) {
        adminMap[a.id] = &a;

        if (a.tempCardId.empty()) {
            std::cerr << "[WARNING] Admin " << a.id << " has no cardId in JSON.\n";
            continue;
        }

        auto it = cardMap.find(a.tempCardId);
        if (it == cardMap.end()){
            std::cerr << "[ERROR] Admin " << a.id
                      << " refers to missing Card ID: " << a.tempCardId << "\n";
            continue;
        }

        Card* card = it->second.get();  // get raw pointer from unique_ptr

        // Check if card is already assigned
        if (card->owner != nullptr) {
            std::cerr << "[ERROR] Card " << card->id
                      << " is already assigned to a User or Admin!\n";
            continue;
        }

        a.card = card;
        card->owner = &a;
    }

    return adminMap;
}

// ============================================================
// 3. Link Cards → Owners (User or Admin)
// ============================================================
 void Linker::linkCardToOwners(std::unordered_map<std::string, std::unique_ptr<Card>>& cardMap,
                               const std::unordered_map<std::string, User*>& userMap,
                               const std::unordered_map<std::string, Admin*>& adminMap)
{
    for (auto& [cardId, cardUptr] : cardMap) {
        Card* c = cardUptr.get();  // get raw pointer to the owned Card
        if (!c) continue;

        if (c->tempOwnerId.empty()) {
            // No owner in JSON — allowed
            continue;
        }

        // Try to find owner in userMap first
        auto uit = userMap.find(c->tempOwnerId);
        if (uit != userMap.end()) {
            if (c->owner == nullptr) {
                c->owner = uit->second;
            }
            continue;
        }

        // Else try adminMap
        auto ait = adminMap.find(c->tempOwnerId);
        if (ait != adminMap.end()) {
            if (c->owner == nullptr) {
                c->owner = ait->second;
            }
            continue;
        }

        std::cerr << "[ERROR] Card " << c->id
                  << " has unknown ownerId in JSON: "
                  << c->tempOwnerId << "\n";
    }
}
