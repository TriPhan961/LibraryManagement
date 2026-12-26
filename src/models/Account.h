#pragma once
#include <string>
struct Account
{
    std::string username, passwordHash, role, readerId;
    bool active = true;
};
