#pragma once
#include <bits/stdc++.h>

class vect2 {

    public:

    vect2();
    vect2(int a, int b);
    vect2(const vect2 &other);
    ~vect2();
    std::string getValues() const;
    vect2 operator+(const vect2 &other) const;
    vect2 operator-(const vect2 &other) const;
    vect2 operator*(int nb) const;
    vect2 operator-() const;
    vect2 operator+=(const vect2 &other);
    vect2 operator-=(const vect2 &other);
    vect2 operator*=(int nb);
    vect2 &operator++();
    vect2 operator++(int);
    vect2 &operator--();
    vect2 operator--(int);
    int &operator[](int index);
    int operator[](int index) const;
    vect2 &operator=(const vect2 &other);
    bool operator==(const vect2 &other) const;
    bool operator!=(const vect2 &other) const;


    private:

    int _vec[2];
};

vect2 operator*(int nb, const vect2 &src);
std::ostream &operator<<(std::ostream &os, const vect2 &other);