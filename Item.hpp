
#ifndef ITEM_HPP
#define ITEM_HPP

#include <string>
#include "ItemComponent.hpp"

class Item : public ItemComponent
{
private:
    std::string name;
    int ID;
    int departmentID;
    double price;

public:
    Item(const std::string& name, int ID,
        int departmentID, double price);

    std::string getName() const override;
    int getID() const;
    int getDepartmentID() const;
    double getPrice() const override;

    void setPrice(double price);
    bool operator==(const Item& other) const;
};

#endif