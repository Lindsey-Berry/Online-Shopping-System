#ifndef ITEMLISTFACTORY_HPP
#define ITEMLISTFACTORY_HPP

#include "ShoppingCart.hpp"
#include "WishList.hpp"

class ItemListFactory
{
public:
    virtual ~ItemListFactory() = default;

    virtual ShoppingCart createShoppingCart() = 0;
    virtual WishList createWishList() = 0;
};

class ShoppingListFactory : public ItemListFactory
{
public:
    ShoppingCart createShoppingCart() override;
    WishList createWishList() override;
};

#endif
