#include "StoreGUI.hpp"
#include <string>
#include <sstream>
#include <iomanip>

void StoreGUI::showDepartment(int index)
{
    selectedDepartment = index;

    controller.enterDepartment(index);
    const Department& department =
        controller.getDepartment(index);

    std::string name = department.getName();

    std::wstring wideName(name.begin(), name.end());

    SetWindowTextW(
        departmentLabel,
        wideName.c_str()
    );

    // Clear the previous department's items
    SendMessageW(itemList, LB_RESETCONTENT, 0, 0);

    // Display each item in the selected department
    for (const Item& item : department.getItems())
    {
        std::ostringstream text;

        text << item.getName()
            << " - $"
            << std::fixed
            << std::setprecision(2)
            << item.getPrice();

        std::string itemText = text.str();

        std::wstring wideText(
            itemText.begin(),
            itemText.end()
        );

        SendMessageW(
            itemList,
            LB_ADDSTRING,
            0,
            reinterpret_cast<LPARAM>(
                wideText.c_str())
        );
    }
}

LRESULT CALLBACK StoreGUI::WindowProc(
    HWND hwnd,
    UINT message,
    WPARAM wParam,
    LPARAM lParam)
{
    if (message == WM_NCCREATE)
    {
        CREATESTRUCTW* create =
            reinterpret_cast<CREATESTRUCTW*>(lParam);

        SetWindowLongPtrW(
            hwnd,
            GWLP_USERDATA,
            reinterpret_cast<LONG_PTR>(
                create->lpCreateParams)
        );
    }

    StoreGUI* gui = reinterpret_cast<StoreGUI*>(
        GetWindowLongPtrW(hwnd, GWLP_USERDATA)
        );

    switch (message)
    {
    case WM_CREATE:

        CreateWindowW(
            L"BUTTON", L"Books",
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            40, 30, 180, 50,
            hwnd, (HMENU)101, nullptr, nullptr
        );

        CreateWindowW(
            L"BUTTON", L"Music",
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            240, 30, 180, 50,
            hwnd, (HMENU)102, nullptr, nullptr
        );

        CreateWindowW(
            L"BUTTON", L"Software",
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            40, 95, 180, 50,
            hwnd, (HMENU)103, nullptr, nullptr
        );

        CreateWindowW(
            L"BUTTON", L"Video",
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            240, 95, 180, 50,
            hwnd, (HMENU)104, nullptr, nullptr
        );

        gui->departmentLabel = CreateWindowW(
            L"STATIC", L"Select a department",
            WS_VISIBLE | WS_CHILD,
            40, 175, 380, 25,
            hwnd, nullptr, nullptr, nullptr
        );

        gui->itemList = CreateWindowW(
            L"LISTBOX", nullptr,
            WS_VISIBLE | WS_CHILD | WS_BORDER |
            WS_VSCROLL | LBS_NOTIFY,
            40, 210, 380, 180,
            hwnd, (HMENU)201, nullptr, nullptr
        );

        CreateWindowW(
            L"BUTTON", L"Add to Cart",
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            40, 410, 180, 40,
            hwnd, (HMENU)105, nullptr, nullptr
        );

        CreateWindowW(
            L"BUTTON", L"Add to Wish List",
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            240, 410, 180, 40,
            hwnd, (HMENU)106, nullptr, nullptr
        );

        gui->cartTotalLabel = CreateWindowW(
            L"STATIC", L"Cart Total: $0.00",
            WS_VISIBLE | WS_CHILD,
            40, 470, 380, 25,
            hwnd, nullptr, nullptr, nullptr
        );
        CreateWindowW(
            L"BUTTON", L"View Cart",
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            40, 510, 180, 40,
            hwnd, (HMENU)107, nullptr, nullptr
        );
        CreateWindowW(
            L"BUTTON", L"View Wish List",
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            240, 510, 180, 40,
            hwnd, (HMENU)108, nullptr, nullptr
        );
        CreateWindowW(
            L"BUTTON", L"Subscribe to New Items",
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            40, 565, 180, 40,
            hwnd, (HMENU)109, nullptr, nullptr
        );

        CreateWindowW(
            L"BUTTON", L"Subscribe to Price Alerts",
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            240, 565, 180, 40,
            hwnd, (HMENU)110, nullptr, nullptr
        );

        CreateWindowW(
            L"BUTTON", L"View Notifications",
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            40, 620, 180, 40,
            hwnd, (HMENU)111, nullptr, nullptr
        );
        CreateWindowW(
            L"BUTTON", L"Purchase Bundle",
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            240, 620, 180, 40,
            hwnd, (HMENU)112, nullptr, nullptr
        );
        CreateWindowW(
            L"BUTTON", L"Clear Cart",
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            40, 675, 180, 45,
            hwnd, (HMENU)114, nullptr, nullptr
        );
        CreateWindowW(
            L"BUTTON", L"Checkout",
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            240, 675, 180, 45,
            hwnd, (HMENU)113, nullptr, nullptr
        );
        return 0;

    case WM_COMMAND:

        if (gui != nullptr)
        {
            switch (LOWORD(wParam))
            {
            case 101:
                gui->showDepartment(0);
                break;

            case 102:
                gui->showDepartment(1);
                break;

            case 103:
                gui->showDepartment(2);
                break;

            case 104:
                gui->showDepartment(3);
                break;
            case 105:
                gui->addSelectedItem(true);
                break;
            case 106:
                gui->addSelectedItem(false);
                break;
            case 107:
                gui->showCart();
                break;

            case 108:
                gui->showWishList();
                break;
            case 109:
                gui->subscribeToNewItems();
                break;

            case 110:
                gui->subscribeToPriceReduction();
                break;

            case 111:
                gui->showNotifications();
                break;
            case 112:
                gui->purchaseBundle();
                break;
            case 113:
                gui->checkout(hwnd);
                break;
            case 114:
                gui->clearCart();
                break;
            }
        }

        return 0;

    case WM_CLOSE:
        if (gui != nullptr)
        {
            gui->checkout(hwnd);
        }
        else
        {
            DestroyWindow(hwnd);
        }

        return 0;

    case WM_DESTROY:

        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(
        hwnd, message, wParam, lParam
    );
}

void StoreGUI::run()
{
    HINSTANCE instance = GetModuleHandleW(nullptr);

    WNDCLASSW wc = {};

    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.lpszClassName = L"StoreWindow";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    if (!RegisterClassW(&wc))
        return;

    HWND hwnd = CreateWindowExW(
        0,
        L"StoreWindow",
        L"Online Shopping Store",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        490,
        800,
        nullptr,
        nullptr,
        instance,
        this
    );

    if (hwnd == nullptr)
    {
        return;
    }

    controller.enterStore();

    ShowWindow(hwnd, SW_SHOW);

    MSG msg = {};

    while (GetMessageW(&msg, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}

void StoreGUI::addSelectedItem(bool toCart)
{
    int selectedItem = static_cast<int>(
        SendMessageW(itemList, LB_GETCURSEL, 0, 0)
        );

    if (selectedDepartment == -1 ||
        selectedItem == LB_ERR)
    {
        MessageBoxW(
            nullptr,
            L"Please select an item first.",
            L"No Item Selected",
            MB_OK
        );

        return;
    }

    if (toCart)
    {
        controller.addToCart(
            selectedDepartment, selectedItem);

        updateCartTotal();

        MessageBoxW(
            nullptr,
            L"Item added to shopping cart.",
            L"Shopping Cart",
            MB_OK
        );
    }
    else
    {
        controller.addToWishList(
            selectedDepartment, selectedItem);

        MessageBoxW(
            nullptr,
            L"Item added to wish list.",
            L"Wish List",
            MB_OK
        );
    }
}

void StoreGUI::updateCartTotal()
{
    std::wostringstream text;

    text << L"Cart Total: $"
        << std::fixed
        << std::setprecision(2)
        << controller.getCartTotal();

    SetWindowTextW(
        cartTotalLabel,
        text.str().c_str()
    );
}

void StoreGUI::showCart()
{
    std::string contents =
        controller.getCartContents();

    std::wstring wideContents(
        contents.begin(), contents.end());

    MessageBoxW(
        nullptr,
        wideContents.c_str(),
        L"Shopping Cart",
        MB_OK
    );
}

void StoreGUI::showWishList()
{
    std::string contents =
        controller.getWishListContents();

    std::wstring wideContents(
        contents.begin(), contents.end());

    MessageBoxW(
        nullptr,
        wideContents.c_str(),
        L"Wish List",
        MB_OK
    );
}

void StoreGUI::subscribeToNewItems()
{
    if (selectedDepartment == -1)
    {
        MessageBoxW(
            nullptr,
            L"Please select a department first.",
            L"Notifications",
            MB_OK
        );

        return;
    }

    controller.subscribeToNewItems(
        selectedDepartment);

    MessageBoxW(
        nullptr,
        L"You are subscribed to new item notifications.",
        L"Subscription Confirmed",
        MB_OK
    );
}

void StoreGUI::subscribeToPriceReduction()
{
    int selectedItem = static_cast<int>(
        SendMessageW(itemList, LB_GETCURSEL, 0, 0)
        );

    if (selectedDepartment == -1 ||
        selectedItem == LB_ERR)
    {
        MessageBoxW(
            nullptr,
            L"Please select an item first.",
            L"Notifications",
            MB_OK
        );

        return;
    }

    controller.subscribeToPriceReduction(
        selectedDepartment, selectedItem);

    MessageBoxW(
        nullptr,
        L"You are subscribed to price reduction notifications.",
        L"Subscription Confirmed",
        MB_OK
    );
}

void StoreGUI::showNotifications()
{
    std::string contents =
        controller.getNotifications();

    std::wstring wideContents(
        contents.begin(), contents.end());

    MessageBoxW(
        nullptr,
        wideContents.c_str(),
        L"Notifications",
        MB_OK
    );
}

void StoreGUI::purchaseBundle()
{
    if (selectedDepartment == -1)
    {
        MessageBoxW(
            nullptr,
            L"Please select a department first.",
            L"Purchase Bundle",
            MB_OK
        );

        return;
    }

    int result = MessageBoxW(
        nullptr,
        L"Would you like to purchase all items "
        L"in this department as a bundle?",
        L"Confirm Bundle Purchase",
        MB_YESNO | MB_ICONQUESTION
    );

    if (result == IDYES)
    {
        controller.purchaseBundle(selectedDepartment);

        updateCartTotal();

        MessageBoxW(
            nullptr,
            L"Department bundle added to shopping cart.",
            L"Purchase Bundle",
            MB_OK
        );
    }
}

void StoreGUI::checkout(HWND hwnd)
{
    if (checkedOut)
    {
        return;
    }

    std::ostringstream text;

    text << controller.getCartContents()
        << "\n\nWould you like to complete checkout?";

    std::string contents = text.str();

    std::wstring wideContents(
        contents.begin(), contents.end());

    int result = MessageBoxW(
        hwnd,
        wideContents.c_str(),
        L"Confirm Checkout",
        MB_YESNO | MB_ICONQUESTION
    );

    if (result == IDYES)
    {
        double total = controller.checkout();

        checkedOut = true;

        updateCartTotal();

        std::wostringstream receipt;

        receipt << L"Purchase complete!\n\n"
            << L"Total Paid: $"
            << std::fixed
            << std::setprecision(2)
            << total
            << L"\n\nThank you for shopping with us!";

        MessageBoxW(
            hwnd,
            receipt.str().c_str(),
            L"Checkout Complete",
            MB_OK | MB_ICONINFORMATION
        );

        DestroyWindow(hwnd);
    }
}

void StoreGUI::clearCart()
{
    int result = MessageBoxW(
        nullptr,
        L"Are you sure you want to remove all "
        L"items from your shopping cart?",
        L"Confirm Clear Cart",
        MB_YESNO | MB_ICONQUESTION
    );

    if (result == IDYES)
    {
        controller.clearCart();

        updateCartTotal();

        MessageBoxW(
            nullptr,
            L"Your shopping cart has been cleared.",
            L"Shopping Cart",
            MB_OK
        );
    }
}