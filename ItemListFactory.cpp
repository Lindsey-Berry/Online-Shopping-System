#include "ItemListFactory.hpp"

ShoppingCart ShoppingListFactory::createShoppingCart()
{
    return ShoppingCart();
}

WishList ShoppingListFactory::createWishList()
{
    return WishList();
}