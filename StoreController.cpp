#include "StoreController.hpp"
#include "DepartmentFactory.hpp"
#include "ItemBundle.hpp"
#include <iostream>
#include <limits>
#include <sstream>
#include <iomanip>
#include "ItemIterator.hpp"

using namespace std;

StoreController::StoreController()
    : store(Store::getInstance()), customer("Guest")
{
    initializeStore();
}

void StoreController::initializeStore()
{
    BookFactory bookFactory;
    MusicFactory musicFactory;
    SoftwareFactory softwareFactory;
    VideoFactory videoFactory;

    departments.push_back(bookFactory.createDepartment());
    departments.push_back(musicFactory.createDepartment());
    departments.push_back(softwareFactory.createDepartment());
    departments.push_back(videoFactory.createDepartment());

    // Book department
    departments[0]->addItem(
        Item("Calculus Textbook", 101, 1, 39.99));

    departments[0]->addItem(
        Item("History Textbook", 102, 1, 24.99));

    // Music department
    departments[1]->addItem(
        Item("Classical Music Album", 201, 2, 14.99));

    departments[1]->addItem(
        Item("Jazz Album", 202, 2, 12.99));

    // Software department
    departments[2]->addItem(
        Item("Photo Editing Software", 301, 3, 49.99));

    departments[2]->addItem(
        Item("Antivirus Software", 302, 3, 29.99));

    // Video department
    departments[3]->addItem(
        Item("History Documentary", 401, 4, 19.99));

    departments[3]->addItem(
        Item("Comedy Movie", 402, 4, 14.99));

    for (const auto& department : departments)
    {
        store.addDepartment(*department);
    }
}

void StoreController::browseDepartments()
{
    int departmentChoice;

    cout << "\n===== DEPARTMENTS =====" << endl;

    for (size_t i = 0; i < departments.size(); i++)
    {
        cout << i + 1 << ". "
            << departments[i]->getName() << endl;
    }

    cout << "0. Return to main menu" << endl;
    cout << "Select department: ";

    if (!(cin >> departmentChoice))
    {
        return;
    }

    if (departmentChoice < 1 ||
        departmentChoice > static_cast<int>(departments.size()))
    {
        return;
    }

    Department& department =
        *departments[departmentChoice - 1];

    department.enter(customer);

    int choice = -1;

    while (choice != 0)
    {
        view.showDepartment(department);

        cout << "\n1. Add item to shopping cart" << endl;
        cout << "2. Add item to wish list" << endl;
        cout << "3. Subscribe to new item notifications" << endl;
        cout << "4. Subscribe to price reductions" << endl;
        cout << "5. Purchase department bundle" << endl;
        cout << "6. Demonstrate new item notification" << endl;
        cout << "7. Demonstrate price reduction" << endl;
        cout << "0. Return to main menu" << endl;
        cout << "Enter choice: ";

        if (!(cin >> choice))
        {
            break;
        }

        if (choice == 1 || choice == 2 ||
            choice == 4 || choice == 7)
        {
            int itemID;

            cout << "Enter item ID: ";

            if (!(cin >> itemID))
            {
                break;
            }

            bool found = false;

            for (const Item& item : department.getItems())
            {
                if (item.getID() == itemID)
                {
                    found = true;

                    if (choice == 1)
                    {
                        customer.getShoppingCart().addItem(item);
                        cout << "Item added to cart." << endl;
                    }
                    else if (choice == 2)
                    {
                        customer.getWishList().addItem(item);
                        cout << "Item added to wish list." << endl;
                    }
                    else if (choice == 4)
                    {
                        department.addPriceObserver(customer, itemID);
                        cout << "Subscription added." << endl;
                    }
                    else if (choice == 7)
                    {
                        department.reducePrice(
                            itemID, item.getPrice() * 0.8);

                        cout << "Price reduced by 20%." << endl;
                    }

                    break;
                }
            }

            if (!found)
            {
                cout << "Item not found." << endl;
            }
        }
        else if (choice == 3)
        {
            department.addObserver(customer);
            cout << "Subscription added." << endl;
        }
        else if (choice == 5)
        {
            ItemBundle bundle(
                department.getName() + " Bundle");

            for (const Item& item : department.getItems())
            {
                bundle.add(make_shared<Item>(item));
            }

            customer.getShoppingCart().addItem(
                bundle.toItem(
                    9000 + department.getDepartmentID(),
                    department.getDepartmentID()));

            cout << "Bundle added to cart." << endl;
        }
        else if (choice == 6)
        {
            static int nextID = 10000;

            department.addItem(
                Item("New Sample Product", nextID++,
                    department.getDepartmentID(), 9.99));

            cout << "New product added." << endl;
        }
    }

    department.exit(customer);
}

void StoreController::run()
{
    store.enter(customer);

    int choice = 0;

    while (choice != 5)
    {
        view.showMenu();

        if (!(cin >> choice))
        {
            if (cin.eof())
            {
                store.exit(customer);
                return;
            }

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid input." << endl;
            continue;
        }

        switch (choice)
        {
        case 1:
            browseDepartments();
            break;

        case 2:
            view.showCart(customer);
            break;

        case 3:
            view.showWishList(customer);
            break;

        case 4:
            view.showNotifications(customer);
            break;

        case 5:
            view.showCheckout(store.exit(customer));
            break;

        default:
            cout << "Invalid choice." << endl;
        }
    }
}

const Department& StoreController::getDepartment(int index) const
{
    return *departments.at(index);
}

void StoreController::addToCart(
    int departmentIndex, int itemIndex)
{
    const Item& item = departments.at(departmentIndex)
        ->getItems().at(itemIndex);

    customer.getShoppingCart().addItem(item);
}

void StoreController::addToWishList(
    int departmentIndex, int itemIndex)
{
    const Item& item = departments.at(departmentIndex)
        ->getItems().at(itemIndex);

    customer.getWishList().addItem(item);
}

double StoreController::getCartTotal() 
{
    return customer.getShoppingCart().getTotal();
}

std::string StoreController::getCartContents()
{
    std::ostringstream text;

    ItemIterator iterator =
        customer.getShoppingCart().createIterator();

    while (iterator.hasNext())
    {
        const Item& item = iterator.next();

        text << item.getName()
            << " - $"
            << std::fixed
            << std::setprecision(2)
            << item.getPrice()
            << "\n";
    }

    text << "\nTotal: $"
        << std::fixed
        << std::setprecision(2)
        << getCartTotal();

    return text.str();
}

std::string StoreController::getWishListContents()
{
    std::ostringstream text;

    ItemIterator iterator =
        customer.getWishList().createIterator();

    while (iterator.hasNext())
    {
        const Item& item = iterator.next();

        text << item.getName()
            << " - $"
            << std::fixed
            << std::setprecision(2)
            << item.getPrice()
            << "\n";
    }

    if (text.str().empty())
    {
        return "Your wish list is empty.";
    }

    return text.str();
}

void StoreController::subscribeToNewItems(
    int departmentIndex)
{
    departments.at(departmentIndex)
        ->addObserver(customer);
}

void StoreController::subscribeToPriceReduction(
    int departmentIndex, int itemIndex)
{
    Department& department =
        *departments.at(departmentIndex);

    const Item& item =
        department.getItems().at(itemIndex);

    department.addPriceObserver(
        customer, item.getID());
}

std::string StoreController::getNotifications()
{
    std::ostringstream text;

    for (const std::string& message :
        customer.getNotifications())
    {
        text << message << "\n";
    }

    if (text.str().empty())
    {
        return "You have no new notifications.";
    }

    return text.str();
}

void StoreController::purchaseBundle(int departmentIndex)
{
    Department& department =
        *departments.at(departmentIndex);

    ItemBundle bundle(
        department.getName() + " Bundle");

    for (const Item& item : department.getItems())
    {
        bundle.add(std::make_shared<Item>(item));
    }

    customer.getShoppingCart().addItem(
        bundle.toItem(
            9000 + department.getDepartmentID(),
            department.getDepartmentID()));
}

void StoreController::enterStore()
{
    store.enter(customer);
}

void StoreController::enterDepartment(int departmentIndex)
{
    departments.at(departmentIndex)->enter(customer);
}

double StoreController::checkout()
{
    return store.exit(customer);
}

void StoreController::clearCart()
{
    customer.getShoppingCart().clear();
}