
#ifndef WISHLIST_HPP
#define WISHLIST_HPP

#include "ItemList.hpp"

class WishList : public ItemList
{
public:
    std::string getListType() const override;
};

#endif
