#pragma once
#include <string>
class Validator
{
public:
    static bool book(const std::string &title, const std::string &author, int quantity);
    static bool reader(const std::string &name, const std::string &phone, const std::string &email);
};
