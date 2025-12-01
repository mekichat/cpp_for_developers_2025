#pragma once
#include <nlohmann/json.hpp>
#include "Card.hpp"
#include "User.hpp"
#include "Admin.hpp"
#include "Floor.hpp"

using json = nlohmann::json;

// A temporary fields for IDs are used to help linking after load:
// - Card: ownerId  
// - User: cardId  
// - Admin: cardId  
// These are not part of runtime object model, only used during JSON load.

//  JSON serialization declarations
void to_json(json& j, const Card& c);
void from_json(const json& j, Card& c);

void to_json(json& j, const User& u);
void from_json(const json& j, User& u);

void to_json(json& j, const Admin& a);
void from_json(const json& j, Admin& a);

void to_json(json& j, const Floor& f);
void from_json(const json& j, Floor& f);
