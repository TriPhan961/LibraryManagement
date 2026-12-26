#include "BookService.h"
#include <sstream>
std::string BookService::makeId() const
{
    int max = 0;
    for (int i = 0; i < data.books.size(); ++i)
    {
        const std::string &id = data.books.at(i).id;
        int n = 0;
        std::stringstream(id.substr(2)) >> n;
        if (n > max)
            max = n;
    }
    std::ostringstream o;
    o << "BK";
    if (max + 1 < 100)
        o << '0';
    if (max + 1 < 10)
        o << '0';
    o << max + 1;
    return o.str();
}
bool BookService::add(const std::string &t, const std::string &a, const std::string &c, const std::string &p, int qty, std::string &e)
{
    if (!librarian)
    {
        e = "Khong co quyen quan ly sach.";
        return false;
    }
    if (t.empty() || a.empty() || qty < 1)
    {
        e = "Ten, tac gia va so luong phai hop le.";
        return false;
    }
    for (int i = 0; i < data.books.size(); ++i)
        if (data.books.at(i).status == "ACTIVE" && data.books.at(i).title == t && data.books.at(i).author == a)
        {
            e = "Sach cung ten va tac gia da ton tai.";
            return false;
        }
    Book b;
    b.id = makeId();
    b.title = t;
    b.author = a;
    b.category = c;
    b.publisher = p;
    b.totalQty = qty;
    b.availableQty = qty;
    b.status = "ACTIVE";
    data.books.append(b);
    if (!data.saveAll())
    {
        e = "Khong the ghi tep du lieu.";
        return false;
    }
    return true;
}
bool BookService::update(const std::string &id, const std::string &t, const std::string &a, const std::string &c, const std::string &p, int total, std::string &e)
{
    if (!librarian)
    {
        e = "Khong co quyen quan ly sach.";
        return false;
    }
    for (int i = 0; i < data.books.size(); ++i)
    {
        Book &b = data.books.at(i);
        if (b.id == id)
        {
            int borrowed = b.totalQty - b.availableQty;
            if (t.empty() || a.empty() || total < borrowed)
            {
                e = "Thong tin khong hop le hoac tong so ban nho hon so dang muon.";
                return false;
            }
            b.title = t;
            b.author = a;
            b.category = c;
            b.publisher = p;
            b.totalQty = total;
            b.availableQty = total - borrowed;
            return data.saveAll();
        }
    }
    e = "Khong tim thay sach.";
    return false;
}
bool BookService::deactivate(const std::string &id, std::string &e)
{
    if (!librarian)
    {
        e = "Khong co quyen quan ly sach.";
        return false;
    }
    for (int i = 0; i < data.books.size(); ++i)
        if (data.books.at(i).id == id)
        {
            data.books.at(i).status = "INACTIVE";
            return data.saveAll();
        }
    e = "Khong tim thay sach.";
    return false;
}
