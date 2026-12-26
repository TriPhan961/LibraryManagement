#pragma once
#include <string>
struct BorrowRecord
{
    std::string id, readerId, bookId, borrowDate, dueDate, returnDate, status;
};
