#include "bigint.hpp"

bigint::bigint()
{
    _str = "0";
}

bigint::bigint(unsigned int n)
{
    std::stringstream ss;
    ss << n;
    _str = ss.str();
}

bigint::bigint(const bigint &other)
{
    _str = other._str;
}

bigint::~bigint()
{
}

std::string bigint::getStr() const
{
    return _str;
}

unsigned int my_atoi(const std::string str)
{
    std::stringstream ss(str);
    unsigned int nb;
    ss >> nb;
    return nb;
}

bigint bigint::operator+(const bigint &other) const
{
    bigint temp(*this);
    std::string s1 = _str;
    std::string s2 = other._str;
    std::string result;
    int retenue = 0;
    int somme;

    while (s1.size() < s2.size())
        s1 = "0" + s1;
    while (s1.size() > s2.size())
        s2 = "0" + s2;
    for (int i = s1.size() - 1; i >= 0; i--)
    {
        somme = (s1[i] - '0') + (s2[i] - '0') + retenue;
        retenue = somme / 10;
        result = char('0' + (somme % 10)) + result;
    }
    if (retenue)
        result = char('0' + (retenue % 10)) + result;
    temp._str = result;
    return temp;
}

bigint bigint::operator+=(const bigint &other)
{
    *this = *this + other;
    return *this;
}

bigint &bigint::operator++()
{
    *this += bigint(1);
    return *this;
}

bigint bigint::operator++(int)
{
    bigint temp(*this);
    ++*this;
    return temp;
}

bigint bigint::operator>>(unsigned int nb) const
{
    bigint temp(*this);
    unsigned int i = 0;
    int index;

    for (index = _str.size() - 1; index >= 0 && i < nb; index--)
    {
        temp._str.erase(index);
        i++;
    }
    if (index < 0)
        temp._str = "0";
    return temp;
}

bigint bigint::operator<<(unsigned int nb) const
{
    bigint temp(*this);
    unsigned int i = 0;

    while (i < nb)
    {
        temp._str = temp._str + "0";
        i++;
    }
    return temp;
}

bigint bigint::operator>>(const bigint &other) const
{
    bigint temp(*this);
    unsigned int i = 0;
    int index;

    for (index = _str.size() - 1; index >= 0 && i < my_atoi(other._str); index--)
    {
        temp._str.erase(index);
        i++;
    }
    if (index < 0)
        temp._str = "0";
    return temp;
}

bigint bigint::operator<<(const bigint &other) const
{
    bigint temp(*this);
    unsigned int i = 0;

    while (i < my_atoi(other._str))
    {
        temp._str = temp._str + "0";
        i++;
    }
    return temp;
}

bigint bigint::operator>>=(unsigned int nb)
{
    *this = *this >> nb;
    return *this;
}

bigint bigint::operator<<=(unsigned int nb)
{
    *this = *this << nb;
    return *this;
}

bigint bigint::operator>>=(const bigint &other)
{
    *this = *this >> my_atoi(other._str);
    return *this;
}

bigint bigint::operator<<=(const bigint &other)
{
    *this = *this << my_atoi(other._str);
    return *this;
}

bigint &bigint::operator=(const bigint &other)
{
    if (this != &other)
        _str = other._str;
    return *this;
}

bool bigint::operator==(const bigint &other) const
{
    return _str == other._str;
}

bool bigint::operator!=(const bigint &other) const
{
    return _str != other._str;
}

bool bigint::operator>(const bigint &other) const
{
    int len1 = _str.size();
    int len2 = other._str.size();

    if (len1 != len2)
        return len1 > len2;
    return _str > other._str;
}

bool bigint::operator<(const bigint &other) const
{
    if (*this > other || *this == other)
        return false;
    return true;
}

bool bigint::operator>=(const bigint &other) const
{
    if (*this > other || *this == other)
        return true;
    return false;
}

bool bigint::operator<=(const bigint &other) const
{
    if (*this < other || *this == other)
        return true;
    return false;
}

std::ostream &operator<<(std::ostream &os, const bigint &src)
{
    os << src.getStr();
    return os;
}
