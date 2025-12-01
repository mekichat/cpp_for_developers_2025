#pragma once
#include <string>
#include <regex>
#include <stdexcept>

class Person {
public:
    std::string id;
    std::string name;
    std::string email;
    std::string phone;    

    Person() = default;
    Person(const std::string& id_,
               const std::string& name_,
               const std::string& email_,
               const std::string& phone_) :
        id(id_), name(name_), email(email_), phone(phone_) {
        validateEmail(email);
        validatePhone(phone);
    }

    static void validateEmail(const std::string& e);
    static void validatePhone(const std::string& p);
};
