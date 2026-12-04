#include "Customer.hpp"

Customer::Customer(const std::string& name)
{
    this->name = name;
    department = nullptr;
}

std::string Customer::getName() const
{
    return name;
}

ShoppingCart& Customer::getShoppingCart()
{
    return shoppingCart;
}

WishList& Customer::getWishList()
{
    return wishList;
}

Department* Customer::getDepartment() const
{
    return department;
}

void Customer::setDepartment(Department* department)
{
    this->department = department;
}

void Customer::update(const std::string& message)
{
    notifications.push_back(message);
}

const std::vector<std::string>&
Customer::getNotifications() const
{
    return notifications;
}