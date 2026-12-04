#include "Item.hpp"

Item::Item(const std::string& name, int ID,
    int departmentID, double price)
{
    this->name = name;
	this->ID = ID;
    this->departmentID = departmentID;
	this->price = price;
}

std::string Item::getName() const
{
    return name;
}

int Item::getID() const
{
    return ID;
}

int Item::getDepartmentID() const
{
    return departmentID;
}

double Item::getPrice() const
{
    return price;
}

void Item::setPrice(double price)
{
    this->price = price;
}

bool Item::operator==(const Item& other) const
{
    return ID == other.ID;
}
