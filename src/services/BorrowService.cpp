#include "BorrowService.h"
#include <ctime>
#include <cstdio>
#include <sstream>
static std::string dateAfter(int days)
{
    std::time_t t = std::time(nullptr) + static_cast<std::time_t>(days) * 24 * 60 * 60;
    std::tm *d = std::localtime(&t);
    char b[16];
    std::strftime(b, sizeof(b), "%Y-%m-%d", d);
    return b;
}
static int numberId(const std::string &id)
{
    int n = 0;
    std::stringstream(id.substr(2)) >> n;
    return n;
}
static bool validDate(const std::string &value)
{
    int y = 0, m = 0, d = 0;
    if (value.size() != 10 || value[4] != '-' || value[7] != '-' || std::sscanf(value.c_str(), "%d-%d-%d", &y, &m, &d) != 3)
        return false;
    std::tm date = {};
    date.tm_year = y - 1900;
    date.tm_mon = m - 1;
    date.tm_mday = d;
    std::mktime(&date);
    char formatted[16];
    std::strftime(formatted, sizeof(formatted), "%Y-%m-%d", &date);
    return value == formatted;
}
static bool overdue(const std::string &date)
{
    if (!validDate(date))
        return false;
    return date < dateAfter(0);
}
bool BorrowService::borrow(const std::string &rid, const std::string &bid, const std::string &dueDate, std::string &error)
{
    if (!librarian)
    {
        error = "Khong co quyen lap phieu muon.";
        return false;
    }
    Reader *reader = nullptr;
    Book *book = nullptr;
    int active = 0, maxId = 0;
    bool late = false;
    for (int i = 0; i < data.readers.size(); ++i)
        if (data.readers.at(i).id == rid && data.readers.at(i).status == "ACTIVE")
            reader = &data.readers.at(i);
    for (int i = 0; i < data.books.size(); ++i)
        if (data.books.at(i).id == bid && data.books.at(i).status == "ACTIVE")
            book = &data.books.at(i);
    for (int i = 0; i < data.borrows.size(); ++i)
    {
        const BorrowRecord &r = data.borrows.at(i);
        if (numberId(r.id) > maxId)
            maxId = numberId(r.id);
        if (r.readerId == rid && r.status != "RETURNED")
        {
            ++active;
            if (overdue(r.dueDate))
                late = true;
        }
    }
    std::string today = dateAfter(0);
    if (!reader || !book)
    {
        error = "Khong tim thay doc gia hoac sach dang hoat dong.";
        return false;
    }
    if (book->availableQty < 1)
    {
        error = "Sach da het ban co the muon.";
        return false;
    }
    if (late || active >= 5)
    {
        error = "Doc gia co sach qua han hoac da dat gioi han 5 quyen.";
        return false;
    }
    if (!validDate(dueDate) || dueDate < today)
    {
        error = "Han tra phai la ngay hop le va khong som hon ngay muon.";
        return false;
    }
    std::ostringstream id;
    id << "BR";
    if (maxId + 1 < 100)
        id << '0';
    if (maxId + 1 < 10)
        id << '0';
    id << maxId + 1;
    BorrowRecord r;
    r.id = id.str();
    r.readerId = rid;
    r.bookId = bid;
    r.borrowDate = today;
    r.dueDate = dueDate;
    r.returnDate = "NULL";
    r.status = "BORROWING";
    --book->availableQty;
    data.borrows.append(r);
    return data.saveAll();
}
bool BorrowService::giveBack(const std::string &id, std::string &error)
{
    if (!librarian)
    {
        error = "Khong co quyen ghi nhan tra sach.";
        return false;
    }
    for (int i = 0; i < data.borrows.size(); ++i)
    {
        BorrowRecord &r = data.borrows.at(i);
        if (r.id == id && r.status != "RETURNED")
        {
            r.returnDate = dateAfter(0);
            r.status = "RETURNED";
            for (int j = 0; j < data.books.size(); ++j)
                if (data.books.at(j).id == r.bookId && data.books.at(j).availableQty < data.books.at(j).totalQty)
                    ++data.books.at(j).availableQty;
            return data.saveAll();
        }
    }
    error = "Khong tim thay phieu muon dang mo.";
    return false;
}
bool BorrowService::updateDueDate(const std::string &id, const std::string &date, std::string &error)
{
    if (!librarian)
    {
        error = "Khong co quyen thay doi han tra.";
        return false;
    }
    if (!validDate(date))
    {
        error = "Ngay han tra khong hop le.";
        return false;
    }
    for (int i = 0; i < data.borrows.size(); ++i)
    {
        BorrowRecord &r = data.borrows.at(i);
        if (r.id == id && r.status != "RETURNED")
        {
            if (date < r.borrowDate)
            {
                error = "Han tra khong the truoc ngay muon.";
                return false;
            }
            r.dueDate = date;
            return data.saveAll();
        }
    }
    error = "Khong tim thay phieu dang muon.";
    return false;
}
bool BorrowService::updateAllDueDates(const std::string &date, std::string &error)
{
    if (!librarian)
    {
        error = "Khong co quyen thay doi han tra.";
        return false;
    }
    if (!validDate(date))
    {
        error = "Ngay han tra khong hop le.";
        return false;
    }
    int count = 0;
    for (int i = 0; i < data.borrows.size(); ++i)
    {
        const BorrowRecord &r = data.borrows.at(i);
        if (r.status != "RETURNED")
        {
            if (date < r.borrowDate)
            {
                error = "Ngay han moi som hon ngay muon cua mot so phieu; khong co du lieu nao duoc doi.";
                return false;
            }
            ++count;
        }
    }
    if (count == 0)
    {
        error = "Hien khong co phieu muon nao dang mo.";
        return false;
    }
    for (int i = 0; i < data.borrows.size(); ++i)
        if (data.borrows.at(i).status != "RETURNED")
            data.borrows.at(i).dueDate = date;
    return data.saveAll();
}
