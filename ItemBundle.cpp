#include "ItemBundle.hpp"

ItemBundle::ItemBundle(const std::string& name)
{
    this->name = name;
}

void ItemBundle::add(std::shared_ptr<ItemComponent> component)
{
    components.push_back(component);
}

std::string ItemBundle::getName() const
{
    return name;
}

double ItemBundle::getPrice() const
{
    double total = 0.0;

    for (const auto& component : components)
    {
        total += component->getPrice();
    }

    return total;
}

Item ItemBundle::toItem(int ID, int departmentID) const
{
    return Item(name, ID, departmentID, getPrice());
}