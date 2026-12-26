#include "CSVHandler.h"
#include <fstream>
#include <filesystem>
#include <cstdio>
#ifdef _WIN32
#include <windows.h>
#endif
namespace fs = std::filesystem;
static std::string quote(const std::string &s)
{
    std::string r = "\"";
    for (char c : s)
    {
        if (c == '\"')
            r += "\"\"";
        else
            r += c;
    }
    return r + '\"';
}
static LinkedList<std::string> parse(const std::string &line)
{
    LinkedList<std::string> fields;
    std::string value;
    bool inQuote = false;
    for (size_t i = 0; i < line.size(); ++i)
    {
        char c = line[i];
        if (c == '\"')
        {
            if (inQuote && i + 1 < line.size() && line[i + 1] == '\"')
            {
                value += '\"';
                ++i;
            }
            else
                inQuote = !inQuote;
        }
        else if (c == ',' && !inQuote)
        {
            fields.append(value);
            value.clear();
        }
        else
            value += c;
    }
    fields.append(value);
    return fields;
}
static bool readFile(const std::string &path, const char *header, LinkedList<std::string> &lines)
{
    std::ifstream f(path);
    if (!f)
    {
        std::ofstream create(path);
        if (!create)
            return false;
        create << header << '\n';
        return true;
    }
    std::string line;
    if (std::getline(f, line))
        while (std::getline(f, line))
            lines.append(line);
    return true;
}
static bool atomicWrite(const std::string &path, const std::string &content)
{
    std::string tmp = path + ".tmp";
    {
        std::ofstream f(tmp, std::ios::binary | std::ios::trunc);
        if (!f)
            return false;
        f << content;
        f.flush();
        if (!f)
            return false;
    }
#ifdef _WIN32
    if (!MoveFileExA(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
    {
        std::remove(tmp.c_str());
        return false;
    }
    return true;
#else
    std::error_code ec;
    fs::rename(tmp, path, ec);
    if (ec)
    {
        std::remove(tmp.c_str());
        return false;
    }
    return true;
#endif
}
CSVHandler::CSVHandler(const std::string &d) : directory(d) {}
bool CSVHandler::loadAll()
{
    std::error_code ec;
    fs::create_directories(directory, ec);
    if (ec)
        return false;
    bool ok = readBooks() && readReaders() && readBorrows() && readAccounts();
    if (accounts.size() == 0)
    {
        Account a;
        a.username = "admin";
        a.passwordHash = "admin123";
        a.role = "LIBRARIAN";
        a.readerId = "NULL";
        accounts.append(a);
        ok = saveAll() && ok;
    }
    return ok;
}
bool CSVHandler::saveAll() { return writeBooks() && writeReaders() && writeBorrows() && writeAccounts(); }
bool CSVHandler::readBooks()
{
    LinkedList<std::string> lines;
    if (!readFile(directory + "/books.csv", "BookID,Title,Author,Category,Publisher,TotalQty,AvailableQty,Status", lines))
        return false;
    for (int i = 0; i < lines.size(); ++i)
    {
        auto p = parse(lines.at(i));
        if (p.size() >= 8)
        {
            Book b;
            b.id = p.at(0);
            b.title = p.at(1);
            b.author = p.at(2);
            b.category = p.at(3);
            b.publisher = p.at(4);
            b.totalQty = std::stoi(p.at(5));
            b.availableQty = std::stoi(p.at(6));
            b.status = p.at(7);
            books.append(b);
        }
    }
    return true;
}
bool CSVHandler::readReaders()
{
    LinkedList<std::string> lines;
    if (!readFile(directory + "/readers.csv", "ReaderID,FullName,Phone,Email,Status", lines))
        return false;
    for (int i = 0; i < lines.size(); ++i)
    {
        auto p = parse(lines.at(i));
        if (p.size() >= 5)
        {
            Reader r;
            r.id = p.at(0);
            r.fullName = p.at(1);
            r.phone = p.at(2);
            r.email = p.at(3);
            r.status = p.at(4);
            readers.append(r);
        }
    }
    return true;
}
bool CSVHandler::readBorrows()
{
    LinkedList<std::string> lines;
    if (!readFile(directory + "/borrow_records.csv", "BorrowID,ReaderID,BookID,BorrowDate,DueDate,ReturnDate,Status", lines))
        return false;
    for (int i = 0; i < lines.size(); ++i)
    {
        auto p = parse(lines.at(i));
        if (p.size() >= 7)
        {
            BorrowRecord b;
            b.id = p.at(0);
            b.readerId = p.at(1);
            b.bookId = p.at(2);
            b.borrowDate = p.at(3);
            b.dueDate = p.at(4);
            b.returnDate = p.at(5);
            b.status = p.at(6);
            borrows.append(b);
        }
    }
    return true;
}
bool CSVHandler::readAccounts()
{
    LinkedList<std::string> lines;
    if (!readFile(directory + "/accounts.csv", "Username,PasswordHash,Role,ReaderID", lines))
        return false;
    for (int i = 0; i < lines.size(); ++i)
    {
        auto p = parse(lines.at(i));
        if (p.size() >= 4)
        {
            Account a;
            a.username = p.at(0);
            a.passwordHash = p.at(1);
            a.role = p.at(2);
            a.readerId = p.at(3);
            accounts.append(a);
        }
    }
    return true;
}
bool CSVHandler::writeBooks()
{
    std::string s = "BookID,Title,Author,Category,Publisher,TotalQty,AvailableQty,Status\n";
    for (int i = 0; i < books.size(); ++i)
    {
        const Book &b = books.at(i);
        s += quote(b.id) + "," + quote(b.title) + "," + quote(b.author) + "," + quote(b.category) + "," + quote(b.publisher) + "," + std::to_string(b.totalQty) + "," + std::to_string(b.availableQty) + "," + b.status + "\n";
    }
    return atomicWrite(directory + "/books.csv", s);
}
bool CSVHandler::writeReaders()
{
    std::string s = "ReaderID,FullName,Phone,Email,Status\n";
    for (int i = 0; i < readers.size(); ++i)
    {
        const Reader &r = readers.at(i);
        s += quote(r.id) + "," + quote(r.fullName) + "," + quote(r.phone) + "," + quote(r.email) + "," + r.status + "\n";
    }
    return atomicWrite(directory + "/readers.csv", s);
}
bool CSVHandler::writeBorrows()
{
    std::string s = "BorrowID,ReaderID,BookID,BorrowDate,DueDate,ReturnDate,Status\n";
    for (int i = 0; i < borrows.size(); ++i)
    {
        const BorrowRecord &b = borrows.at(i);
        s += b.id + "," + b.readerId + "," + b.bookId + "," + b.borrowDate + "," + b.dueDate + "," + b.returnDate + "," + b.status + "\n";
    }
    return atomicWrite(directory + "/borrow_records.csv", s);
}
bool CSVHandler::writeAccounts()
{
    std::string s = "Username,PasswordHash,Role,ReaderID\n";
    for (int i = 0; i < accounts.size(); ++i)
    {
        const Account &a = accounts.at(i);
        s += quote(a.username) + "," + quote(a.passwordHash) + "," + a.role + "," + a.readerId + "\n";
    }
    return atomicWrite(directory + "/accounts.csv", s);
}
