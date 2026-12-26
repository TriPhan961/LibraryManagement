#include "Validator.h"
bool Validator::book(const std::string &t, const std::string &a, int q) { return !t.empty() && !a.empty() && q > 0; }
bool Validator::reader(const std::string &n, const std::string &p, const std::string &e)
{
    if (n.empty() || p.size() != 10)
        return false;
    for (char c : p)
        if (c < '0' || c > '9')
            return false;
    size_t at = e.find('@'), dot = e.rfind('.');
    return at != std::string::npos && at > 0 && dot != std::string::npos && dot > at + 1 && dot + 1 < e.size();
}
