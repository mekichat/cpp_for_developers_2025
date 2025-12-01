#include "PersistenceUtil.hpp"
#include "Serialization.hpp"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

PersistenceUtil::LoadedData
PersistenceUtil::loadData(const std::string& usersFile,
                          const std::string& adminsFile,
                          const std::string& floorsFile)
{
    LoadedData result; 
    result.users  = PersistenceUtil::loadList<User>(usersFile);
    result.admins = PersistenceUtil::loadList<Admin>(adminsFile);
    result.floors = PersistenceUtil::loadList<Floor>(floorsFile);
    return result;
}


// New functions for cardMap
void PersistenceUtil::saveCardMap(
    const std::string& filepath,
    const std::unordered_map<std::string, std::unique_ptr<Card>>& cardMap)
{
    json j = json::array();
    for (auto const& [id, ptr] : cardMap) {
        j.push_back(*ptr);      // dereference unique_ptr to Card — uses to_json(Card)
    }
    std::ofstream ofs(filepath);
    if (!ofs) {
        std::cerr << "Could not open file for writing: " << filepath << "\n";
        return;
    }
    ofs << std::setw(4) << j << std::endl;
}

std::unordered_map<std::string, std::unique_ptr<Card>> 
PersistenceUtil::loadCardMap(const std::string& filepath)
{
    std::ifstream ifs(filepath);
    if (!ifs) {
        std::cerr << "Could not open file: " << filepath << "\n";
        return {};
    }
    json j;
    ifs >> j;

    std::unordered_map<std::string, std::unique_ptr<Card>> cardMap;
    for (auto& item : j) {
        Card c = item.get<Card>();      // uses from_json(Card)
        auto up = std::make_unique<Card>(std::move(c));
        cardMap[up->id] = std::move(up);
    }
    return cardMap;
}



