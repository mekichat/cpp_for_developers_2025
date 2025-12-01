#pragma once
#include <windows.h>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <nlohmann/json.hpp> 
#include <vector>
#include <string>
#include <list> // for linked-list

#include "Card.hpp"
#include "User.hpp"
#include "Admin.hpp"
#include "Floor.hpp"

using json = nlohmann::json;

class PersistenceUtil {

public:
    struct LoadedData {
        std::vector<User>  users;
        std::vector<Admin> admins;
        std::vector<Floor> floors;
    };

    static void setColor(int colorCode) {
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        SetConsoleTextAttribute(h, colorCode);
    }


    static LoadedData loadData(const std::string&, const std::string&, const std::string&);  

    template<typename T>
    static std::vector<T> loadList(const std::string& filepath);    

    template<typename T>
    static void saveList(const std::string& filepath, const std::vector<T>& list);

    static std::unordered_map<std::string, std::unique_ptr<Card>> loadCardMap(const std::string& filepath);

    static void saveCardMap(const std::string& filepath, const std::unordered_map<std::string,
                     std::unique_ptr<Card>>& cardMap);

};


// ========== TEMPLATE DEFINITIONS ==========

template<typename T>
std::vector<T> PersistenceUtil::loadList(const std::string& filepath) {
    std::ifstream ifs(filepath);
    if (!ifs) {
        std::cerr << "Could not open file: " << filepath << "\n";
        return {};
    }

    json j;
    ifs >> j;

    std::vector<T> result;
    for (auto& item : j) {
        T obj;
        item.get_to(obj);
        result.push_back(std::move(obj));
    }
    return result;
}

template<typename T>
void PersistenceUtil::saveList(const std::string& filepath, const std::vector<T>& list) {
    json j = json::array();
    for (const auto& elem : list)
        j.push_back(elem);

    std::ofstream ofs(filepath);
    if (!ofs) {
        std::cerr << "Could not open file for writing: " << filepath << "\n";
        return;
    }

    ofs << std::setw(4) << j << std::endl;
}

