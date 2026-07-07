#include "searchable_array_bag.hpp"

searchable_array_bag::searchable_array_bag() : array_bag()
{
}

searchable_array_bag::searchable_array_bag(const searchable_array_bag &src) : array_bag(src)
{
}

searchable_array_bag::~searchable_array_bag()
{
    delete this->data;
    data = NULL;
    size = 0;
}

bool searchable_array_bag::has(int nb) const
{
    int i = 0;
    while (i < size)
    {
        if (data[i] == nb)
            return true;
        i++;
    }
    return false;
}