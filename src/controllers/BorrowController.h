#pragma once
#include "../services/BorrowService.h"
class BorrowController
{
    BorrowService service;

public:
    BorrowController(CSVHandler &d, bool admin) : service(d, admin) {}
    bool borrow(const std::string &reader, const std::string &book, const std::string &dueDate, std::string &error) { return service.borrow(reader, book, dueDate, error); }
    bool giveBack(const std::string &id, std::string &error) { return service.giveBack(id, error); }
    bool updateDueDate(const std::string &id, const std::string &date, std::string &error) { return service.updateDueDate(id, date, error); }
    bool updateAllDueDates(const std::string &date, std::string &error) { return service.updateAllDueDates(date, error); }
};
