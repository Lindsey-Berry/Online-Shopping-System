#include "ItemIterator.hpp"

ItemIterator::ItemIterator(const std::vector<Item>& items)
    : items(items), position(0)
{
}

bool ItemIterator::hasNext() const
{
    return position < items.size();
}

const Item& ItemIterator::next()
{
    return items.at(position++);
}