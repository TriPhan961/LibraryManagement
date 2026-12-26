#pragma once
#include "../repository/CSVHandler.h"
class BorrowService
{
    CSVHandler &data;
    bool librarian;

public:
    BorrowService(CSVHandler &d, bool admin) : data(d), librarian(admin) {}
    const LinkedList<BorrowRecord> &all() const { return data.borrows; }
    bool borrow(const std::string &readerId, const std::string &bookId, const std::string &dueDate, std::string &);
    bool giveBack(const std::string &, std::string &);
    bool updateDueDate(const std::string &borrowId, const std::string &dueDate, std::string &);
    bool updateAllDueDates(const std::string &dueDate, std::string &);
};
