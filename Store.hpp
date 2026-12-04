#include <vector>
#include "Department.hpp"
#include "Customer.hpp"


#ifndef STORE_HPP
#define STORE_HPP

#include <string>

class Store
{
private:
    std::string name;
    std::vector<Department*> departments;
    std::vector<Customer*> customers;

    Store(const std::string& name);

public:
    std::string getName() const;
    void addDepartment(Department& department);

    void enter(Customer& customer);
    double exit(Customer& customer);

    const std::vector<Department*>& getDepartments() const;
    const std::vector<Customer*>& getCustomers() const;

    ShoppingCart getShoppingCart() const;
    WishList getWishList() const;

    static Store& getInstance();

    Store(const Store&) = delete;
    Store& operator=(const Store&) = delete;
};

#endif