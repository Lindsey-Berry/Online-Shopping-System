#ifndef CUSTOMER_HPP
#define CUSTOMER_HPP

#include <string>
#include "ShoppingCart.hpp"
#include "WishList.hpp"
#include "Observer.hpp"

class Department;

class Customer : public Observer
{
private:
    std::string name;
    ShoppingCart shoppingCart;
    WishList wishList;
    Department* department;

    std::vector<std::string> notifications;

public:
    Customer(const std::string& name);

    std::string getName() const;
    ShoppingCart& getShoppingCart();
    WishList& getWishList();
    Department* getDepartment() const;

    void setDepartment(Department* department);

    void update(const std::string& message) override;

    const std::vector<std::string>& getNotifications() const;
};

#endif
