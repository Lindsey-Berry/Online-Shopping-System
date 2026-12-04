#ifndef ITEMBUNDLE_HPP
#define ITEMBUNDLE_HPP

#include <vector>
#include <memory>
#include "ItemComponent.hpp"
#include "Item.hpp"

class ItemBundle : public ItemComponent
{
private:
    std::string name;
    std::vector<std::shared_ptr<ItemComponent>> components;

public:
    ItemBundle(const std::string& name);

    void add(std::shared_ptr<ItemComponent> component);

    std::string getName() const override;
    double getPrice() const override;

    Item toItem(int ID, int departmentID) const;
};

#endif
