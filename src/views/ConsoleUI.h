#pragma once
#include "../repository/CSVHandler.h"
#include <string>
class ConsoleUI { CSVHandler& data; bool login(std::string& role,std::string& readerId); void librarianMenu(); void readerMenu(const std::string& readerId); void showBooks(const std::string& filter=""); void showReaders(); void showBorrows(const std::string& readerId=""); void addBook(); void editBook(); void disableBook(); void addReader(); void editReader(); void disableReader(); void borrow(); void giveBack(); void statistics(); std::string input(const char* prompt); int integer(const char* prompt); public: explicit ConsoleUI(CSVHandler& d):data(d){} int run(); };
