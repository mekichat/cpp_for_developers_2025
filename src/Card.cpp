#include "Card.hpp"
#include <unordered_map>
#include "User.hpp"
#include "Admin.hpp"

// ============================================================
//  Build Card Map
// ============================================================

std::unordered_map<std::string, std::unique_ptr<Card>> 
Card::buildCardMapFromVector(const std::vector<Card>& cards) {
    std::unordered_map<std::string, std::unique_ptr<Card>> map;
    for (const auto& c : cards) {
        if (map.contains(c.id)) {
            std::cerr << "[WARNING] Duplicate Card ID in JSON: " << c.id << "\\n";
            continue;
        }
        // create a heap-allocated copy of c
        auto up = std::make_unique<Card>(c);
        map[c.id] = std::move(up);
    }
    return map;
}
