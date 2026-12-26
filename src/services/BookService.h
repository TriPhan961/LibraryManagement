#pragma once
#include "../repository/CSVHandler.h"
class BookService
{
    CSVHandler &data;
    bool librarian;
    std::string makeId() const;

public:
    BookService(CSVHandler &d, bool admin) : data(d), librarian(admin) {}
    const LinkedList<Book> &all() const { return data.books; }
    bool add(const std::string &, const std::string &, const std::string &, const std::string &, int, std::string &);
    bool update(const std::string &, const std::string &, const std::string &, const std::string &, const std::string &, int, std::string &);
    bool deactivate(const std::string &, std::string &);
};
