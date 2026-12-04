#include "Department.hpp"
#include <algorithm>

Department::Department(const std::string& name, int departmentID)
{
	this->name = name;
	this->departmentID = departmentID;
}

std::string Department::getName() const
{
	return name;
}

int Department::getDepartmentID() const
{
	return departmentID;
}

void Department::enter(Customer& customer)
{
	if (std::find(customers.begin(), customers.end(), &customer)
		== customers.end())
	{
		if (customer.getDepartment() != nullptr)
		{
			customer.getDepartment()->exit(customer);
		}

		customers.push_back(&customer);
		customer.setDepartment(this);
	}
}

void Department::exit(Customer& customer)
{
	customers.erase(std::remove(customers.begin(),
		customers.end(), &customer), customers.end());

	customer.setDepartment(nullptr);
}

void Department::addItem(const Item& item)
{
    items.push_back(item);

    notifyObservers("New item added: " + item.getName());
}

const std::vector<Item>& Department::getItems() const
{
	return items;
}

const std::vector<Customer*>& Department::getCustomers() const
{
	return customers;
}
void Department::addObserver(Observer& observer)
{
    observers.push_back(&observer);
}

void Department::addPriceObserver(
    Observer& observer, int itemID)
{
    priceObservers.push_back({ &observer, itemID });
}

void Department::notifyObservers(
    const std::string& message)
{
    for (Observer* observer : observers)
    {
        observer->update(message);
    }
}

void Department::reducePrice(int itemID, double newPrice)
{
    for (Item& item : items)
    {
        if (item.getID() == itemID &&
            newPrice >= 0 &&
            newPrice < item.getPrice())
        {
            item.setPrice(newPrice);

            for (const auto& subscription : priceObservers)
            {
                if (subscription.second == itemID)
                {
                    subscription.first->update(
                        "Price reduced: " + item.getName());
                }
            }

            return;
        }
    }
}