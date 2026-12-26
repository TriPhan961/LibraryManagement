#include "ReaderService.h"
#include <sstream>
#include <algorithm>
#include <cctype>
static bool validReader(const std::string &n, const std::string &p, const std::string &e)
{
    if (n.empty() || p.size() != 10)
        return false;
    for (char c : p)
        if (c < '0' || c > '9')
            return false;
    size_t at = e.find('@'), dot = e.rfind('.');
    return at != std::string::npos && at > 0 && dot != std::string::npos && dot > at + 1 && dot + 1 < e.size();
}
static std::string lower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c)
                   { return static_cast<char>(std::tolower(c)); });
    return s;
}
std::string ReaderService::makeId() const
{
    int max = 0;
    for (int i = 0; i < data.readers.size(); ++i)
    {
        int n = 0;
        std::stringstream(data.readers.at(i).id.substr(2)) >> n;
        if (n > max)
            max = n;
    }
    std::ostringstream o;
    o << "RD";
    if (max + 1 < 100)
        o << '0';
    if (max + 1 < 10)
        o << '0';
    o << max + 1;
    return o.str();
}
bool ReaderService::usernameAvailable(const std::string &username, const std::string &exceptReader) const
{
    std::string key = lower(username);
    for (int i = 0; i < data.accounts.size(); ++i)
    {
        const Account &a = data.accounts.at(i);
        if (a.readerId != exceptReader && lower(a.username) == key)
            return false;
    }
    return true;
}
bool ReaderService::add(const std::string &n, const std::string &p, const std::string &e, const std::string &username, const std::string &password, std::string &error)
{
    if (!librarian)
    {
        error = "Khong co quyen quan ly doc gia.";
        return false;
    }
    if (!validReader(n, p, e))
    {
        error = "Ho ten, so dien thoai 10 chu so hoac email chua hop le.";
        return false;
    }
    if (username.empty())
    {
        error = "Username khong duoc de trong.";
        return false;
    }
    if (password.size() < 6)
    {
        error = "Mat khau can co it nhat 6 ky tu.";
        return false;
    }
    if (!usernameAvailable(username))
    {
        error = "Username da ton tai. Hay chon username khac.";
        return false;
    }
    for (int i = 0; i < data.readers.size(); ++i)
        if (data.readers.at(i).phone == p || lower(data.readers.at(i).email) == lower(e))
        {
            error = "So dien thoai hoac email da duoc su dung.";
            return false;
        }
    Reader r;
    r.id = makeId();
    r.fullName = n;
    r.phone = p;
    r.email = e;
    r.status = "ACTIVE";
    data.readers.append(r);
    Account a;
    a.username = username;
    a.passwordHash = password;
    a.role = "READER";
    a.readerId = r.id;
    data.accounts.append(a);
    return data.saveAll();
}
bool ReaderService::update(const std::string &id, const std::string &n, const std::string &p, const std::string &e, const std::string &username, const std::string &password, std::string &error)
{
    if (!librarian)
    {
        error = "Khong co quyen quan ly doc gia.";
        return false;
    }
    if (!validReader(n, p, e))
    {
        error = "Thong tin doc gia chua hop le.";
        return false;
    }
    if (username.empty())
    {
        error = "Username khong duoc de trong.";
        return false;
    }
    if (!password.empty() && password.size() < 6)
    {
        error = "Mat khau moi can co it nhat 6 ky tu.";
        return false;
    }
    for (int i = 0; i < data.readers.size(); ++i)
    {
        Reader &r = data.readers.at(i);
        if (r.id == id)
        {
            for (int j = 0; j < data.readers.size(); ++j)
                if (j != i && (data.readers.at(j).phone == p || lower(data.readers.at(j).email) == lower(e)))
                {
                    error = "So dien thoai hoac email da ton tai.";
                    return false;
                }
            if (!usernameAvailable(username, id))
            {
                error = "Username da ton tai. Hay chon username khac.";
                return false;
            }
            Account *account = nullptr;
            for (int j = 0; j < data.accounts.size(); ++j)
                if (data.accounts.at(j).readerId == id)
                {
                    account = &data.accounts.at(j);
                    break;
                }
            if (!account)
            {
                error = "Khong tim thay tai khoan cua doc gia.";
                return false;
            }
            r.fullName = n;
            r.phone = p;
            r.email = e;
            account->username = username;
            if (!password.empty())
                account->passwordHash = password;
            return data.saveAll();
        }
    }
    error = "Khong tim thay doc gia.";
    return false;
}
bool ReaderService::deactivate(const std::string &id, std::string &error)
{
    if (!librarian)
    {
        error = "Khong co quyen quan ly doc gia.";
        return false;
    }
    for (int i = 0; i < data.readers.size(); ++i)
        if (data.readers.at(i).id == id)
        {
            data.readers.at(i).status = "INACTIVE";
            return data.saveAll();
        }
    error = "Khong tim thay doc gia.";
    return false;
}
