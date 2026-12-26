#include "AuthService.h"
bool AuthService::login(const std::string &u, const std::string &p, std::string &role, std::string &rid) const
{
    for (int i = 0; i < data.accounts.size(); ++i)
    {
        const Account &a = data.accounts.at(i);
        if (a.username == u && a.passwordHash == p && a.active)
        {
            if (a.role == "READER")
            {
                bool active = false;
                for (int j = 0; j < data.readers.size(); ++j)
                    if (data.readers.at(j).id == a.readerId && data.readers.at(j).status == "ACTIVE")
                        active = true;
                if (!active)
                    return false;
            }
            role = a.role;
            rid = a.readerId;
            return true;
        }
    }
    return false;
}
