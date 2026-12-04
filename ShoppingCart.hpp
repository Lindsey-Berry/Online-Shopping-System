
#ifndef SHOPPINGCART_HPP
#define SHOPPINGCART_HPP

#include "ItemList.hpp"

class ShoppingCart : public ItemList
{
public:
    std::string getListType() const override;
    double getTotal() const;
    void clear();
};

#endif