#include "IDGenerator.h"
#include <sstream>
template <class T>
static std::string next(const LinkedList<T> &rows, const std::string &prefix)
{
    int max = 0;
    for (int i = 0; i < rows.size(); ++i)
    {
        int n = 0;
        std::stringstream(rows.at(i).id.substr(prefix.size())) >> n;
        if (n > max)
            max = n;
    }
    std::ostringstream o;
    o << prefix;
    if (max + 1 < 100)
        o << '0';
    if (max + 1 < 10)
        o << '0';
    o << max + 1;
    return o.str();
}
std::string IDGenerator::bookId(const LinkedList<Book> &x) { return next(x, "BK"); }
std::string IDGenerator::readerId(const LinkedList<Reader> &x) { return next(x, "RD"); }
std::string IDGenerator::borrowId(const LinkedList<BorrowRecord> &x) { return next(x, "BR"); }
