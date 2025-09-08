#include <iostream>
#include <iomanip>
#include "data.h"
#include "utils.h"
#include "user.h"

std::string usernames[MAX_ROWS] = {};
std::string passwords[MAX_ROWS] = {};
std::string adminUsernames[MAX_ROWS] = {};
std::string adminPasswords[MAX_ROWS] = {};
std::string currentUsername;
std::string productNames[MAX_ROWS] = {};
int quantities[MAX_ROWS] = {};
double prices[MAX_ROWS] = {};
int totalQuantities[MAX_ROWS] = {};
double totalPrices[MAX_ROWS] = {};
std::string tempProductNames[MAX_ROWS] = {};
std::string tempUsernames[MAX_ROWS] = {};
std::string tempPasswords[MAX_ROWS] = {};
std::string tempProductNames2[MAX_ROWS] = {};
int tempQuantities[MAX_ROWS] = {};
double tempPrices[MAX_ROWS] = {};

void drawMenu(int selectedOption) {
    system("cls");
    std::cout << "\t\t\t\t\t\t\t\t===========================" << std::endl;
    std::cout << "\t\t\t\t\t\t\t\t      C-Stock Manager" << std::endl;
    std::cout << "\t\t\t\t\t\t\t\t===========================" << std::endl;

    for (int i = 1; i <= 3; ++i) {
        if (i == selectedOption) {
            setConsoleColor(4 + 240);
            std::cout << "\t\t\t\t\t\t\t\t\t" << i << ". ";
        } else {
            resetConsoleColor(); // Reset text color for non-selected options
            std::cout << "\t\t\t\t\t\t\t\t\t" << i << ". ";
        }

        switch (i) {
            case 1:
                std::cout << "Login" << std::endl;
                break;
            case 2:
                std::cout << "Sign Up" << std::endl;
                break;
            case 3:
                std::cout << "Exit" << std::endl;
                break;
        }
    }
    resetConsoleColor(); // Reset text color after drawing the menu
    std::cout << "\t\t\t\t\t\t\t\t===========================" << std::endl;
}

void header() {
    int selectedOption = 1;
    int key;

    do {
        drawMenu(selectedOption);

        key = getArrowKey();

        switch (key) {
            case 72: // Up arrow key
                selectedOption = (selectedOption == 1) ? 3 : selectedOption - 1;
                break;
            case 80: // Down arrow key
                selectedOption = (selectedOption == 3) ? 1 : selectedOption + 1;
                break;
            case 13: // Enter key
                switch (selectedOption) {
                    case 1:
                        system("cls");
                        login();
                        break;
                    case 2:
                        system("cls");
                        signUp();
                        store();
                        break;
                    case 3:
                        std::cout << "\n\t\t\t\t\t\t\t\tExiting C-Stock Manager. Goodbye!" << std::endl;
                        break;
                }
                break;
        }
    } while (key != 13 || selectedOption != 3); // Keep looping until the Enter key is pressed (option selected)
}

int main(){
    checkFiles();
    tempProductsData();
    openAllFiles();
    std::cout << std::fixed << std::setprecision(2);
    header();
    return 0;
}
