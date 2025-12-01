#include "Person.hpp"

void Person::validateEmail(const std::string& e) {
        static std::regex emailPattern(R"(^[^@\s]+@[^@\s]+\.[^@\s]+$)");
        if (!std::regex_match(e, emailPattern)) {
            throw std::invalid_argument("Invalid email: " + e);
        }
}

void Person::validatePhone(const std::string& p) {
        static std::regex pat1(R"(^(07\d{8})$)");
        static std::regex pat2(R"(^\+467\d{8}$)");
        if (!(std::regex_match(p, pat1) || std::regex_match(p, pat2))) {
            throw std::invalid_argument("Invalid phone: " + p);
        }
}