#include "ItemList.hpp"
#include <algorithm>

void ItemList::addItem(const Item& item)
{
    items.push_back(item);
}

const std::vector<Item>& ItemList::getItems() const
{
    return items;
}

void ItemList::removeItem(const Item& item)
{
    items.erase(std::remove(items.begin(), items.end(), item), items.end());
}

ItemIterator ItemList::createIterator() const
{
    return ItemIterator(items);
}