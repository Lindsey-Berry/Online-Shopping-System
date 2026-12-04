#ifndef ITEMCOMPONENT_HPP
#define ITEMCOMPONENT_HPP

#include <string>

class ItemComponent
{
public:
    virtual ~ItemComponent() = default;

    virtual std::string getName() const = 0;
    virtual double getPrice() const = 0;
};

#endif
