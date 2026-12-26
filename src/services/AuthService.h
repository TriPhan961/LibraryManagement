#pragma once
#include "../repository/CSVHandler.h"
class AuthService
{
    CSVHandler &data;

public:
    explicit AuthService(CSVHandler &d) : data(d) {}
    bool login(const std::string &user, const std::string &password, std::string &role, std::string &readerId) const;
};
