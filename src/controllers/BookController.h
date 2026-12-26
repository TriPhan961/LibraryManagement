#pragma once
#include "../services/BookService.h"
class BookController
{
    BookService service;

public:
    BookController(CSVHandler &d, bool admin) : service(d, admin) {}
    bool add(const std::string &t, const std::string &a, const std::string &c, const std::string &p, int n, std::string &e) { return service.add(t, a, c, p, n, e); }
    bool update(const std::string &id, const std::string &t, const std::string &a, const std::string &c, const std::string &p, int n, std::string &e) { return service.update(id, t, a, c, p, n, e); }
    bool deactivate(const std::string &id, std::string &e) { return service.deactivate(id, e); }
};
