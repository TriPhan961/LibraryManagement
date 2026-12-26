#pragma once
#include "../ds/LinkedList.h"
#include "../models/Book.h"
#include "../models/Reader.h"
#include "../models/BorrowRecord.h"
#include "../models/Account.h"
#include <string>
class CSVHandler
{
    std::string directory;
    bool readBooks();
    bool readReaders();
    bool readBorrows();
    bool readAccounts();
    bool writeBooks();
    bool writeReaders();
    bool writeBorrows();
    bool writeAccounts();

public:
    LinkedList<Book> books;
    LinkedList<Reader> readers;
    LinkedList<BorrowRecord> borrows;
    LinkedList<Account> accounts;
    explicit CSVHandler(const std::string &dataDirectory);
    bool loadAll();
    bool saveAll();
};
