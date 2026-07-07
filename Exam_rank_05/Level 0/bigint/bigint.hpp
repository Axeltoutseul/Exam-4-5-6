#pragma once
#include <iostream>
#include <bits/stdc++.h>

class bigint {

    public:

    bigint();
    bigint(unsigned int n);
    bigint(const bigint &other);
    ~bigint();
    std::string getStr() const;
    bigint operator+(const bigint &other) const;
    bigint operator+=(const bigint &other);
    bigint &operator++();
    bigint operator++(int);
    bigint operator>>(unsigned int nb) const;
    bigint operator<<(unsigned int nb) const;
    bigint operator>>(const bigint &other) const;
    bigint operator<<(const bigint &other) const;
    bigint operator>>=(unsigned int nb);
    bigint operator<<=(unsigned int nb);
    bigint operator>>=(const bigint &other);
    bigint operator<<=(const bigint &other);
    bigint &operator=(const bigint &other);
    bool operator==(const bigint &other) const;
    bool operator!=(const bigint &other) const;
    bool operator>(const bigint &other) const;
    bool operator<(const bigint &other) const;
    bool operator>=(const bigint &other) const;
    bool operator<=(const bigint &other) const;


    private:

    std::string _str;
};

std::ostream &operator<<(std::ostream &os, const bigint &src);