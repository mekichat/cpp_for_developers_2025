#include <nlohmann/json.hpp>
#include "Serialization.hpp"
#include "Card.hpp"
#include "User.hpp"
#include "Admin.hpp"
#include "Floor.hpp"


using json = nlohmann::json;

// ====================== Card ======================
void to_json(json& j, const Card& c) {
    j = json{
        {"id", c.id},
        {"clearanceLevel", c.clearanceLevel},
        {"ownerId", c.tempOwnerId} // JSON-only ID for linking
    };
}

void from_json(const json& j, Card& c) {
    j.at("id").get_to(c.id);
    j.at("clearanceLevel").get_to(c.clearanceLevel);
    j.at("ownerId").get_to(c.tempOwnerId);
}

// ====================== User ======================
void to_json(json& j, const User& u) {
    j = json{
        {"id", u.id},
        {"name", u.name},
        {"email", u.email},
        {"phone", u.phone},
        {"cardId", u.tempCardId} // JSON-only card ID
    };
}

void from_json(const json& j, User& u) {
    j.at("id").get_to(u.id);
    j.at("name").get_to(u.name);
    j.at("email").get_to(u.email);
    j.at("phone").get_to(u.phone);
    j.at("cardId").get_to(u.tempCardId);
}

// ====================== Admin ======================
void to_json(json& j, const Admin& a) {
    j = json{
        {"id", a.id},
        {"name", a.name},
        {"email", a.email},
        {"phone", a.phone},
        {"password", a.password},
        {"cardId", a.tempCardId}
    };
}

void from_json(const json& j, Admin& a) {
    j.at("id").get_to(a.id);
    j.at("name").get_to(a.name);
    j.at("email").get_to(a.email);
    j.at("phone").get_to(a.phone);
    j.at("password").get_to(a.password);
    j.at("cardId").get_to(a.tempCardId);
}

// ====================== Floor ======================
void to_json(json& j, const Floor& f) {
    j = json{
        {"id", f.id},
        {"name", f.name},
        {"clearanceLevel", f.clearanceLevel}
        // accessHistory intentionally NOT serialized since it is not persisted
    };
}

void from_json(const json& j, Floor& f) {
    j.at("id").get_to(f.id);
    j.at("name").get_to(f.name);
    j.at("clearanceLevel").get_to(f.clearanceLevel);
}
