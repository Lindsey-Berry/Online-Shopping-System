#include <iostream>
#include <string>
#include "Tests.hpp"
#include "StoreController.hpp"
#include "StoreGUI.hpp"

int main(int argc, char* argv[])
{
    if (argc > 1 && std::string(argv[1]) == "--test")
    {
        runTests();
    }
    else if (argc > 1 && std::string(argv[1]) == "--gui")
    {
        StoreGUI gui;
        gui.run();
    }
    else
    {
        StoreController controller;
        controller.run();
    }

    return 0;
}