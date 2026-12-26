#pragma once
#include "../repository/CSVHandler.h"
class ReaderService
{
    CSVHandler &data;
    bool librarian;
    std::string makeId() const;
    bool usernameAvailable(const std::string &, const std::string &exceptReader = "") const;

public:
    ReaderService(CSVHandler &d, bool admin) : data(d), librarian(admin) {}
    const LinkedList<Reader> &all() const { return data.readers; }
    bool add(const std::string &name, const std::string &phone, const std::string &email, const std::string &username, const std::string &password, std::string &);
    bool update(const std::string &id, const std::string &name, const std::string &phone, const std::string &email, const std::string &username, const std::string &password, std::string &);
    bool deactivate(const std::string &, std::string &);
};
