#include "searchable_tree_bag.hpp"

searchable_tree_bag::searchable_tree_bag() : tree_bag()
{
}

searchable_tree_bag::searchable_tree_bag(const searchable_tree_bag &src) : tree_bag(src)
{
}

searchable_tree_bag::~searchable_tree_bag()
{
    this->clear();
}

bool searchable_tree_bag::has(int nb) const
{
    node *curr = tree;
    while (curr)
    {
        if (curr->value == nb)
            return true;
        if (curr->value > nb)
            curr = curr->l;
        else
            curr = curr->r;
    }
    return false;
}