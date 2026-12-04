#ifndef STORECONTROLLER_HPP
#define STORECONTROLLER_HPP

#include <memory>
#include <vector>
#include "Store.hpp"
#include "StoreView.hpp"

class StoreController
{
private:
    Store& store;
    StoreView view;
    Customer customer;

    std::vector<std::unique_ptr<Department>> departments;

    void initializeStore();
    void browseDepartments();

public:
    StoreController();
    void run();

    const Department& getDepartment(int index) const;
    void addToCart(int departmentIndex, int itemIndex);
    void addToWishList(int departmentIndex, int itemIndex);
    double getCartTotal();

    std::string getCartContents();
    std::string getWishListContents();

    void subscribeToNewItems(int departmentIndex);

    void subscribeToPriceReduction(
        int departmentIndex, int itemIndex);

    std::string getNotifications();
    void purchaseBundle(int departmentIndex);
    void enterStore();
    void enterDepartment(int departmentIndex);
    double checkout();
    void clearCart();
};

#endif
