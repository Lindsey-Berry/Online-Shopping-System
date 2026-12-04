#ifndef STOREGUI_HPP
#define STOREGUI_HPP

#include <Windows.h>
#include "StoreController.hpp"

class StoreGUI
{
public:
    void run();

private:
    StoreController controller;

    HWND departmentLabel = nullptr;
    HWND itemList = nullptr;

    void showDepartment(int index);

    static LRESULT CALLBACK WindowProc(
        HWND hwnd,
        UINT message,
        WPARAM wParam,
        LPARAM lParam
    );

    int selectedDepartment = -1;

    HWND cartTotalLabel = nullptr;

    void addSelectedItem(bool toCart);
    void updateCartTotal();

    void showCart();
    void showWishList();

    void subscribeToNewItems();
    void subscribeToPriceReduction();
    void showNotifications();
    void purchaseBundle();

    void checkout(HWND hwnd);

    bool checkedOut = false;
    void clearCart();
};

#endif
