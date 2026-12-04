#include "ShoppingCart.hpp"

std::string ShoppingCart::getListType() const
{
    return "Shopping Cart";
}

double ShoppingCart::getTotal() const
{
    double total = 0.0;

    for (const Item& item : items)
    {
        total += item.getPrice();
    }

    return total;
}

void ShoppingCart::clear()
{
    items.clear();
}