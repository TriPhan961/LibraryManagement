#pragma once
#include "../services/AuthService.h"
class AuthController
{
    AuthService service;

public:
    explicit AuthController(CSVHandler &d) : service(d) {}
    bool login(const std::string &u, const std::string &p, std::string &role, std::string &readerId) const { return service.login(u, p, role, readerId); }
};
