#pragma once
#include <bits/stdc++.h>
#include "searchable_bag.hpp"

class set {

    public:

    set() = delete;
    set(const set &src) = delete;
    set(searchable_bag &src);
    ~set();
    set &operator=(const set &src) = delete;
    bool has(int nb) const;
    void insert(int);
    void insert(int * , int);
    void print() const;
    void clear();
    searchable_bag &get_bag() const;


    private:

    searchable_bag &my_bag;
};
