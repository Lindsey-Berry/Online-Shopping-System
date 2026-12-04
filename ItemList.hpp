
#ifndef ITEMLIST_HPP
#define ITEMLIST_HPP

#include <vector>
#include <string>
#include "Item.hpp"
#include "ItemIterator.hpp"

class ItemList
{
protected:
    std::vector<Item> items;

public:
    virtual ~ItemList() = default;

    void addItem(const Item& item);
    void removeItem(const Item& item);
    const std::vector<Item>& getItems() const;

    virtual std::string getListType() const = 0;

    ItemIterator createIterator() const;
};

#endif