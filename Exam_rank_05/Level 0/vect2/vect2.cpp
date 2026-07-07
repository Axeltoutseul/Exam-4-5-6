#include "vect2.hpp"

vect2::vect2()
{
    _vec[0] = 0;
    _vec[1] = 0;
}

vect2::vect2(int a, int b)
{
    _vec[0] = a;
    _vec[1] = b;
}

vect2::vect2(const vect2 &other)
{
    _vec[0] = other._vec[0];
    _vec[1] = other._vec[1];
}

vect2::~vect2()
{
}

std::string vect2::getValues() const
{
    std::stringstream ss1;
    std::stringstream ss2;
    ss1 << _vec[0];
    ss2 << _vec[1];
    return "{" + ss1.str() + ", " + ss2.str() + "}";
}

vect2 vect2::operator+(const vect2 &other) const
{
    vect2 temp(*this);
    temp._vec[0] += other._vec[0];
    temp._vec[1] += other._vec[1];
    return temp;
}

vect2 vect2::operator-(const vect2 &other) const
{
    vect2 temp(*this);
    temp._vec[0] -= other._vec[0];
    temp._vec[1] -= other._vec[1];
    return temp;
}

vect2 vect2::operator*(int nb) const
{
    vect2 temp(*this);
    temp._vec[0] *= nb;
    temp._vec[1] *= nb;
    return temp;
}

vect2 vect2::operator-() const
{
    vect2 temp(*this);
    temp._vec[0] = -temp._vec[0];
    temp._vec[1] = -temp._vec[1];
    return temp;
}

vect2 vect2::operator+=(const vect2 &other)
{
    _vec[0] += other._vec[0];
    _vec[1] += other._vec[1];
    return *this;
}

vect2 vect2::operator-=(const vect2 &other)
{
    _vec[0] -= other._vec[0];
    _vec[1] -= other._vec[1];
    return *this;
}

vect2 vect2::operator*=(int nb)
{
    _vec[0] *= nb;
    _vec[1] *= nb;
    return *this;
}

vect2 &vect2::operator++()
{
    _vec[0] += 1;
    _vec[1] += 1;
    return *this;
}

vect2 vect2::operator++(int)
{
    vect2 temp(*this);
    ++*this;
    return temp;
}

vect2 &vect2::operator--()
{
    _vec[0] -= 1;
    _vec[1] -= 1;
    return *this;
}

vect2 vect2::operator--(int)
{
    vect2 temp(*this);
    --*this;
    return temp;
}

int &vect2::operator[](int index)
{
    if (index == 0)
        return _vec[0];
    return _vec[1];
}

int vect2::operator[](int index) const
{
    if (index == 0)
        return _vec[0];
    return _vec[1];
}

vect2 &vect2::operator=(const vect2 &other)
{
    if (this != &other)
    {
        _vec[0] = other._vec[0];
        _vec[1] = other._vec[1];
    }
    return *this;
}

bool vect2::operator==(const vect2 &other) const
{
    if (this == &other)
        return false;
    if (_vec[0] == other._vec[0] && _vec[1] == other._vec[1])
        return true;
    return false;
}

bool vect2::operator!=(const vect2 &other) const
{
    if (_vec[0] != other._vec[0] || _vec[1] != other._vec[1])
        return true;
    return false;
}

vect2 operator*(int nb, const vect2 &src)
{
    vect2 temp(src);
    temp *= nb;
    return temp;
}

std::ostream &operator<<(std::ostream &os, const vect2 &other)
{
    os << other.getValues();
    return os;
}
