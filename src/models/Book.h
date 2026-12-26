#pragma once
#include <string>
struct Book
{
    std::string id, title, author, category, publisher, status;
    int totalQty = 0, availableQty = 0;
};
