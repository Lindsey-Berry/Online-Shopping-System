#ifndef DEPARTMENT_HPP
#define DEPARTMENT_HPP

#include <string>
#include <vector>
#include <utility>
#include "Item.hpp"
#include "Customer.hpp"
#include "Observer.hpp"

class Department
{
protected:
    std::string name;
    int departmentID;
    std::vector<Item> items;
    std::vector<Customer*> customers;
    std::vector<Observer*> observers;

    std::vector<std::pair<Observer*, int>> priceObservers;

public:
    Department(const std::string& name, int departmentID);
    virtual ~Department() = default;

    std::string getName() const;
    int getDepartmentID() const;

    void enter(Customer& customer);
    void exit(Customer& customer);

    void addItem(const Item& item);

    const std::vector<Item>& getItems() const;
    const std::vector<Customer*>& getCustomers() const;

    virtual std::string getDepartmentType() const = 0;
    void addObserver(Observer& observer);

    void addPriceObserver(Observer& observer, int itemID);

    void notifyObservers(const std::string& message);

    void reducePrice(int itemID, double newPrice);
};

#endif
