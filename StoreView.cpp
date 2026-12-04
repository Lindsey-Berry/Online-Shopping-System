#include "StoreView.hpp"
#include <iostream>
#include <iomanip>

using namespace std;

void StoreView::showMenu() const
{
    cout << "\n===== ONLINE SHOPPING STORE =====" << endl;
    cout << "1. Browse departments" << endl;
    cout << "2. View shopping cart" << endl;
    cout << "3. View wish list" << endl;
    cout << "4. View notifications" << endl;
    cout << "5. Checkout and exit" << endl;
    cout << "Enter choice: ";
}

void StoreView::showDepartment(
    const Department& department) const
{
    cout << "\n" << department.getName() << endl;

    for (const Item& item : department.getItems())
    {
        cout << item.getID() << ". "
            << item.getName() << " - $"
            << fixed << setprecision(2)
            << item.getPrice() << endl;
    }
}

void StoreView::showCart(Customer& customer) const
{
    cout << "\nShopping Cart" << endl;

    ItemIterator iterator =
        customer.getShoppingCart().createIterator();

    while (iterator.hasNext())
    {
        const Item& item = iterator.next();

        cout << item.getName() << " - $"
            << fixed << setprecision(2)
            << item.getPrice() << endl;
    }

    cout << "Total: $"
        << customer.getShoppingCart().getTotal()
        << endl;
}

void StoreView::showWishList(Customer& customer) const
{
    cout << "\nWish List" << endl;

    ItemIterator iterator =
        customer.getWishList().createIterator();

    while (iterator.hasNext())
    {
        const Item& item = iterator.next();

        cout << item.getName() << " - $"
            << fixed << setprecision(2)
            << item.getPrice() << endl;
    }
}

void StoreView::showNotifications(
    const Customer& customer) const
{
    cout << "\nNotifications" << endl;

    for (const auto& message :
        customer.getNotifications())
    {
        cout << message << endl;
    }
}

void StoreView::showCheckout(double total) const
{
    cout << "\nCheckout total: $"
        << fixed << setprecision(2)
        << total << endl;

    cout << "Thank you for shopping!" << endl;
}