#pragma once
#include <string>
#include "../ds/LinkedList.h"
#include "../models/Book.h"
#include "../models/Reader.h"
#include "../models/BorrowRecord.h"
class IDGenerator
{
public:
    static std::string bookId(const LinkedList<Book> &);
    static std::string readerId(const LinkedList<Reader> &);
    static std::string borrowId(const LinkedList<BorrowRecord> &);
};
