#include "Store.hpp"
#include "ItemListFactory.hpp"
#include <algorithm>

Store::Store(const std::string& name)
{
    this->name = name;
}

std::string Store::getName() const
{
    return name;
}

void Store::addDepartment(Department& department)
{
    if (std::find_if(departments.begin(), departments.end(),
        [&department](Department* d)
        {
            return d->getDepartmentID() == department.getDepartmentID();
        }) == departments.end())
    {
        departments.push_back(&department);
    }
}

const std::vector<Department*>& Store::getDepartments() const
{
    return departments;
}

const std::vector<Customer*>& Store::getCustomers() const
{
    return customers;
}

void Store::enter(Customer& customer)
{
    if (std::find(customers.begin(), customers.end(), &customer)
        == customers.end())
    {
        customers.push_back(&customer);
    }
}

double Store::exit(Customer& customer)
{
    double total = customer.getShoppingCart().getTotal();

    customer.getShoppingCart().clear();

    if (customer.getDepartment() != nullptr)
    {
        customer.getDepartment()->exit(customer);
    }

    customers.erase(std::remove(customers.begin(),
        customers.end(), &customer), customers.end());

    return total;
}

ShoppingCart Store::getShoppingCart() const
{
    ShoppingListFactory factory;

    return factory.createShoppingCart();
}

WishList Store::getWishList() const
{
    ShoppingListFactory factory;

    return factory.createWishList();
}

Store& Store::getInstance()
{
    static Store instance("Online Shopping Store");

    return instance;
}