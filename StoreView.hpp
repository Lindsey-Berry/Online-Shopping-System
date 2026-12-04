#ifndef STOREVIEW_HPP
#define STOREVIEW_HPP

#include "Department.hpp"
#include "Customer.hpp"

class StoreView
{
public:
    void showMenu() const;
    void showDepartment(const Department& department) const;
    void showCart(Customer& customer) const;
    void showWishList(Customer& customer) const;
    void showNotifications(const Customer& customer) const;
    void showCheckout(double total) const;
};

#endif
