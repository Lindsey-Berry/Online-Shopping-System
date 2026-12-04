#ifndef ITEMITERATOR_HPP
#define ITEMITERATOR_HPP

#include <vector>
#include "Item.hpp"

class ItemIterator
{
private:
    const std::vector<Item>& items;
    std::size_t position;

public:
    ItemIterator(const std::vector<Item>& items);

    bool hasNext() const;
    const Item& next();
};

#endif
