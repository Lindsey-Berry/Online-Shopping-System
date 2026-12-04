#include "Tests.hpp"
#include <iostream>
#include "Store.hpp"
#include "Item.hpp"
#include "ShoppingCart.hpp"
#include "WishList.hpp"
#include "Customer.hpp"
#include "BookDepartment.hpp"
#include "MusicDepartment.hpp"
#include "SoftwareDepartment.hpp"
#include "VideoDepartment.hpp"
#include "DepartmentFactory.hpp"
#include "ItemListFactory.hpp"
#include "ItemBundle.hpp"
#include "StoreView.hpp"

using namespace std;

namespace
{
    void testSingleton(Store& store)
    {
        cout << store.getName() << endl;

        cout << "\nSingleton Test" << endl;

        Store& store2 = Store::getInstance();

        cout << "Store 1 address: " << &store << endl;
        cout << "Store 2 address: " << &store2 << endl;

        if (&store == &store2)
        {
            cout << "Singleton test passed!" << endl;
        }
        else
        {
            cout << "Singleton test failed!" << endl;
        }
    }

    void testItem(Item& book)
    {
        cout << "\nItem Test" << endl;
        cout << "Name: " << book.getName() << endl;
        cout << "Item ID: " << book.getID() << endl;
        cout << "Department ID: " << book.getDepartmentID() << endl;
        cout << "Original Price: $" << book.getPrice() << endl;

        book.setPrice(39.99);

        cout << "Reduced Price: $" << book.getPrice() << endl;
    }

    void testShoppingCart(const Item& book)
    {
        ShoppingCart cart;

        cout << "\n" << cart.getListType() << " Test" << endl;

        cart.addItem(book);

        cout << "Number of items: " << cart.getItems().size() << endl;

        cart.removeItem(book);

        cout << "Number of items after removal: "
            << cart.getItems().size() << endl;
    }

    void testWishList(const Item& book)
    {
        WishList wishList;

        cout << "\n" << wishList.getListType() << " Test" << endl;

        wishList.addItem(book);

        cout << "Number of items: " << wishList.getItems().size() << endl;

        wishList.removeItem(book);

        cout << "Number of items after removal: "
            << wishList.getItems().size() << endl;
    }

    void testCustomer(Customer& customer, const Item& book)
    {
        cout << "\nCustomer Test" << endl;
        cout << "Customer Name: " << customer.getName() << endl;

        customer.getShoppingCart().addItem(book);
        customer.getWishList().addItem(book);

        cout << "Shopping Cart Items: "
            << customer.getShoppingCart().getItems().size() << endl;

        cout << "Wish List Items: "
            << customer.getWishList().getItems().size() << endl;

        if (customer.getDepartment() == nullptr)
        {
            cout << "Customer is not in a department." << endl;
        }
    }

    void testDepartment(Department& books, Customer& customer, const Item& book)
    {
        cout << "\nDepartment Test" << endl;
        cout << "Department Name: " << books.getName() << endl;
        cout << "Department ID: " << books.getDepartmentID() << endl;
        cout << "Department Type: " << books.getDepartmentType() << endl;

        books.addItem(book);

        cout << "Number of items: "
            << books.getItems().size() << endl;

        books.enter(customer);

        cout << "Number of customers: "
            << books.getCustomers().size() << endl;

        cout << "Customer's current department: "
            << customer.getDepartment()->getName() << endl;

        books.exit(customer);

        cout << "Number of customers after exit: "
            << books.getCustomers().size() << endl;

        if (customer.getDepartment() == nullptr)
        {
            cout << "Customer is no longer in a department." << endl;
        }
    }

    void testStoreDepartments(Store& store, Department& books, Department& music, Department& software, Department& video)
    {
        store.addDepartment(books);
        store.addDepartment(music);
        store.addDepartment(software);
        store.addDepartment(video);

        cout << "\nStore Department Test" << endl;

        cout << "Store Name: " << store.getName() << endl;

        cout << "Number of departments: "
            << store.getDepartments().size() << endl;

        for (Department* department : store.getDepartments())
        {
            cout << department->getDepartmentID() << ": "
                << department->getName() << " - "
                << department->getDepartmentType() << endl;
        }
    }

    void testStoreCustomer(Store& store, Department& books, Customer& customer)
    {
        cout << "\nStore Customer Test" << endl;

        store.enter(customer);

        cout << "Customers in store: "
            << store.getCustomers().size() << endl;

        books.enter(customer);

        cout << "Customers in book department: "
            << books.getCustomers().size() << endl;

        store.exit(customer);

        cout << "Customers in store after exit: "
            << store.getCustomers().size() << endl;

        cout << "Customers in book department after exit: "
            << books.getCustomers().size() << endl;
    }

    void testCartTotal(const Item& book1, const Item& book2)
    {
        cout << "\nShopping Cart Total Test" << endl;

        ShoppingCart testCart;


        testCart.addItem(book1);
        testCart.addItem(book2);

        cout << "Number of items: "
            << testCart.getItems().size() << endl;

        cout << "Total: $" << testCart.getTotal() << endl;
    }

    void testCheckout(Store& store, Department& books, const Item& book1, const Item& book2)
    {
        cout << "\nCheckout Test" << endl;

        Customer shopper("Jane Smith");

        store.enter(shopper);
        books.enter(shopper);

        shopper.getShoppingCart().addItem(book1);
        shopper.getShoppingCart().addItem(book2);

        double total = store.exit(shopper);

        cout << "Checkout total: $" << total << endl;

        cout << "Items remaining in cart: "
            << shopper.getShoppingCart().getItems().size() << endl;

        cout << "Customers remaining in store: "
            << store.getCustomers().size() << endl;
    }

    void testStoreItemLists(Store& store)
    {
        cout << "\nStore ItemList Test" << endl;

        ShoppingCart newCart = store.getShoppingCart();
        WishList newWishList = store.getWishList();

        cout << "Shopping Cart Items: "
            << newCart.getItems().size() << endl;

        cout << "Wish List Items: "
            << newWishList.getItems().size() << endl;
    }

    void testDuplicateCustomer(Store& store, Customer& customer)
    {
        cout << "\nDuplicate Customer Test" << endl;

        store.enter(customer);
        store.enter(customer);
        store.enter(customer);

        cout << "Customers in store: "
            << store.getCustomers().size() << endl;

        store.exit(customer);
    }

    void testDuplicateDepartmentCustomer(Department& books, Customer& customer)
    {
        cout << "\nDuplicate Department Customer Test" << endl;

        books.enter(customer);
        books.enter(customer);
        books.enter(customer);

        cout << "Customers in book department: "
            << books.getCustomers().size() << endl;

        books.exit(customer);
    }

    void testDuplicateDepartment(Store& store, Department& books, Department& music, Department& software, Department& video)
    {
        cout << "\nDuplicate Department Test" << endl;

        store.addDepartment(books);
        store.addDepartment(music);
        store.addDepartment(software);
        store.addDepartment(video);

        cout << "Number of departments: "
            << store.getDepartments().size() << endl;
    }

    void testDepartmentMovement(Store& store, Department& books, Department& music, Customer& customer)
    {
        cout << "\nDepartment Movement Test" << endl;

        store.enter(customer);
        books.enter(customer);

        cout << "Books customers: "
            << books.getCustomers().size() << endl;

        music.enter(customer);

        cout << "Books customers after moving: "
            << books.getCustomers().size() << endl;

        cout << "Music customers after moving: "
            << music.getCustomers().size() << endl;

        cout << "Current department: "
            << customer.getDepartment()->getName() << endl;

        cout << "Customers in store: "
            << store.getCustomers().size() << endl;

        store.exit(customer);
    }

    void testFactoryMethod()
    {
        cout << "\nFactory Method Test" << endl;

        BookFactory bookFactory;
        MusicFactory musicFactory;
        SoftwareFactory softwareFactory;
        VideoFactory videoFactory;

        auto factoryBooks = bookFactory.createDepartment();
        auto factoryMusic = musicFactory.createDepartment();
        auto factorySoftware = softwareFactory.createDepartment();
        auto factoryVideo = videoFactory.createDepartment();

        cout << factoryBooks->getName() << endl;
        cout << factoryMusic->getName() << endl;
        cout << factorySoftware->getName() << endl;
        cout << factoryVideo->getName() << endl;
    }

    void testAbstractFactory()
    {
        cout << "\nAbstract Factory Test" << endl;

        ShoppingListFactory concreteFactory;
        ItemListFactory& factory = concreteFactory;

        ShoppingCart cart = factory.createShoppingCart();
        WishList wishList = factory.createWishList();

        cout << cart.getListType() << endl;
        cout << "Number of items: "
            << cart.getItems().size() << endl;

        cout << wishList.getListType() << endl;
        cout << "Number of items: "
            << wishList.getItems().size() << endl;
    }

    void testIterator()
    {
        cout << "\nIterator Test" << endl;

        ShoppingCart cart;

        Item book1("Calculus Textbook", 201, 1, 39.99);
        Item book2("History Textbook", 202, 1, 24.99);

        cart.addItem(book1);
        cart.addItem(book2);

        ItemIterator iterator = cart.createIterator();

        while (iterator.hasNext())
        {
            const Item& item = iterator.next();

            cout << item.getName() << ": $"
                << item.getPrice() << endl;
        }
    }

    void testObserver()
    {
        cout << "\nObserver Test" << endl;

        Customer subscriber("Alice");
        Customer otherCustomer("Bob");

        BookDepartment department;

        department.addObserver(subscriber);
        department.addPriceObserver(subscriber, 501);

        Item textbook("Statistics Textbook", 501, 1, 59.99);

        department.addItem(textbook);
        department.reducePrice(501, 39.99);

        cout << "Alice's notifications:" << endl;

        for (const string& message :
            subscriber.getNotifications())
        {
            cout << message << endl;
        }

        cout << "Bob's notifications: "
            << otherCustomer.getNotifications().size()
            << endl;
    }

    void testComposite()
    {
        cout << "\nComposite Test" << endl;

        ItemBundle bundle("Mathematics Book Bundle");

        bundle.add(std::make_shared<Item>(
            "Calculus Textbook", 601, 1, 39.99));

        bundle.add(std::make_shared<Item>(
            "Statistics Textbook", 602, 1, 29.99));

        bundle.add(std::make_shared<Item>(
            "Algebra Textbook", 603, 1, 24.99));

        cout << "Bundle name: "
            << bundle.getName() << endl;

        cout << "Bundle price: $"
            << bundle.getPrice() << endl;

        ShoppingCart cart;

        cart.addItem(bundle.toItem(604, 1));

        cout << "Shopping cart total: $"
            << cart.getTotal() << endl;
    }

    void testStoreView()
    {
        cout << "\nStore View Test" << endl;

        StoreView view;
        Customer shopper("Alice");

        Item book("Calculus Textbook", 701, 1, 39.99);

        shopper.getShoppingCart().addItem(book);
        shopper.getWishList().addItem(book);

        view.showMenu();
        view.showCart(shopper);
        view.showWishList(shopper);
        view.showCheckout(39.99);
    }

    void testClearCart()
    {
        cout << "\nClear Cart Test" << endl;

        Customer customer("Test Customer");

        Item book("Calculus Textbook", 101, 1, 39.99);
        Item album("Jazz Album", 202, 2, 12.99);

        customer.getShoppingCart().addItem(book);
        customer.getShoppingCart().addItem(album);

        customer.getWishList().addItem(book);

        cout << "Items before clearing: "
            << customer.getShoppingCart().getItems().size()
            << endl;

        cout << "Total before clearing: $"
            << customer.getShoppingCart().getTotal()
            << endl;

        customer.getShoppingCart().clear();

        cout << "Items after clearing: "
            << customer.getShoppingCart().getItems().size()
            << endl;

        cout << "Total after clearing: $"
            << customer.getShoppingCart().getTotal()
            << endl;

        cout << "Wish list items remaining: "
            << customer.getWishList().getItems().size()
            << endl;
    }
} 

void runTests()
{
    static bool alreadyRun = false;
    if (alreadyRun) return;
    alreadyRun = true;

    Store& store = Store::getInstance();
    testSingleton(store);

    Item book("Calculus Textbook", 101, 1, 49.99);
    testItem(book);
    testShoppingCart(book);
    testWishList(book);
    Customer customer("John Smith");
    testCustomer(customer, book);

    BookFactory bookCreator;
    MusicFactory musicCreator;
    SoftwareFactory softwareCreator;
    VideoFactory videoCreator;

    static auto bookPtr = bookCreator.createDepartment();
    static auto musicPtr = musicCreator.createDepartment();
    static auto softwarePtr = softwareCreator.createDepartment();
    static auto videoPtr = videoCreator.createDepartment();

    Department& books = *bookPtr;
    Department& music = *musicPtr;
    Department& software = *softwarePtr;
    Department& video = *videoPtr;

    testDepartment(books, customer, book);
    testStoreDepartments(store, books, music, software, video);
    testStoreCustomer(store, books, customer);

    Item book1("Calculus Textbook", 201, 1, 39.99);
    Item book2("History Textbook", 202, 1, 24.99);
    testCartTotal(book1, book2);
    testCheckout(store, books, book1, book2);
    testStoreItemLists(store);
    testDuplicateCustomer(store, customer);
    testDuplicateDepartmentCustomer(books, customer);
    testDuplicateDepartment(store, books, music, software, video);
    testDepartmentMovement(store, books, music, customer);
    testFactoryMethod();
    testAbstractFactory();
    testIterator();
    testObserver();
    testComposite();
    testStoreView();
    testClearCart();
}
