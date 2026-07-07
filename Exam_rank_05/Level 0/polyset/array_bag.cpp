#include "array_bag.hpp"
#include <iostream>

array_bag::array_bag() : data(NULL), size(0)
{
}

array_bag::array_bag(const array_bag &other) : data(NULL), size(0)
{
    if (other.size > 0)
    {
        data = new int[other.size];
        size = other.size;
        for (int i = 0; i < size; i++)
        {
            data[i] = other.data[i];
        }
    }
}

array_bag &array_bag::operator=(const array_bag &other)
{
    if (this != &other)
    {
        clear();
        if (other.size > 0)
        {
            data = new int[other.size];
            size = other.size;
            for (int i = 0; i < size; i++)
            {
                data[i] = other.data[i];
            }
        }
        else
        {
            data = NULL;
            size = 0;
        }
    }
    return *this;
}

array_bag::~array_bag()
{
    clear();
}

void array_bag::insert(int x)
{
    int *new_data = new int[size + 1];
    for (int i = 0; i < size; i++)
    {
        new_data[i] = data[i];
    }
    new_data[size] = x;
    delete[] data;
    data = new_data;
    size = size + 1;
}

void array_bag::insert(int *arr, int n)
{
    if (arr == NULL)
    {
        return;
    }
    if (n <= 0)
    {
        return;
    }
    for (int i = 0; i < n; i++)
    {
        insert(arr[i]);
    }
}

void array_bag::print() const
{
    for (int i = 0; i < size; i++)
    {
        std::cout << data[i];
        if (i + 1 < size)
        {
            std::cout << " ";
        }
    }
    std::cout << std::endl;
}

void array_bag::clear()
{
    if (data != NULL)
    {
        delete[] data;
    }
    data = NULL;
    size = 0;
}

int array_bag::size_() const
{
    return size;
}