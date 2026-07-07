#pragma once
#include "array_bag.hpp"
#include "searchable_bag.hpp"
#include <bits/stdc++.h>

class searchable_array_bag : public array_bag, public searchable_bag {

    public:

    searchable_array_bag();
    searchable_array_bag(const searchable_array_bag &src);
    ~searchable_array_bag();
    searchable_array_bag &operator=(const searchable_array_bag &src);
    bool has(int nb) const;
};