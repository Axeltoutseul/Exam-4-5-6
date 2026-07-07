#include "set.hpp"
#include "searchable_array_bag.hpp"

set::set(searchable_bag &src) : my_bag(src)
{
}

set::~set()
{
}

bool set::has(int nb) const
{
    return my_bag.has(nb);
}

void set::insert(int nb)
{
    this->my_bag.insert(nb);
}

void set::insert(int *tab, int nb)
{
    this->my_bag.insert(tab, nb);
}

void set::print() const
{
    my_bag.print();
}

void set::clear()
{
    my_bag.clear();
}

searchable_bag &set::get_bag() const
{
    return this->my_bag;
}
