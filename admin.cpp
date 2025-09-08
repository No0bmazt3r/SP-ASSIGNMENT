#include "admin.h"
#include "utils.h"
#include "data.h"
#include "user.h"
#include "product.h"
#include <iostream>

void drawAdminEditUsersMenu(int selectedOption, int maxOption) {
    system("cls");
    std::cout << "\t\t\t\t\t\t\t\t===============================" << std::endl;
    std::cout << "\t\t\t\t\t\t\t\t    Admin Edit User Menu" << std::endl;
    std::cout << "\t\t\t\t\t\t\t\t===============================" << std::endl;

    for (int i = 1; i <= maxOption; ++i) {
        if (i == selectedOption) {
            setConsoleColor(4 + 240);
            std::cout << "\t\t\t\t\t\t\t\t\t" << i << ". ";
        } else {
            resetConsoleColor(); // Reset text color for non-selected options
            std::cout << "\t\t\t\t\t\t\t\t\t" << i << ". ";
        }

        switch (i) {
            case 1:
                std::cout << "Edit User" << std::endl;
                break;
            case 2:
                std::cout << "Delete User" << std::endl;
                break;
            case 3:
                std::cout << "Exit" << std::endl;
                break;
        }
    }
    resetConsoleColor(); // Reset text color after drawing the menu
    std::cout << "\t\t\t\t\t\t\t\t===============================" << std::endl;
}

void adminEditUsers() {
    int option = 1;
    int key;

    do {
        drawAdminEditUsersMenu(option, 3);

        key = getArrowKey();

        switch (key) {
            case 72: // Up arrow key
                option = (option == 1) ? 3 : option - 1;
                break;
            case 80: // Down arrow key
                option = (option == 3) ? 1 : option + 1;
                break;
            case 13: // Enter key
                switch (option) {
                    case 1:
                        viewUsers();
                        editUser();
                        break;
                    case 2:
                        viewUsers();
                        adminDeleteUser();
                        break;
                }
                break;
        }
    } while (key != 13 || option != 3);
}

void drawAdminMenu(int selectedOption, int maxOption) {
    system("cls");
    std::cout << "\t\t\t\t\t\t\t\t===============================" << std::endl;
    std::cout << "\t\t\t\t\t\t\t\t         Admin Menu" << std::endl;
    std::cout << "\t\t\t\t\t\t\t\t===============================" << std::endl;

    for (int i = 1; i <= maxOption; ++i) {
        if (i == selectedOption) {
            setConsoleColor(4 + 240);
            std::cout << "\t\t\t\t\t\t\t\t\t" << i << ". ";
        } else {
            resetConsoleColor(); // Reset text color for non-selected options
            std::cout << "\t\t\t\t\t\t\t\t\t" << i << ". ";
        }

        switch (i) {
            case 1:
                std::cout << "View All Users" << std::endl;
                break;
            case 2:
                std::cout << "View All Products" << std::endl;
                break;
            case 3:
                std::cout << "Log Out" << std::endl;
        }
    }
    resetConsoleColor(); // Reset text color after drawing the menu
    std::cout << "\t\t\t\t\t\t\t\t===============================" << std::endl;
}

void admin() {
    int option = 1;
    int key;

    do {
        drawAdminMenu(option,3);

        key = getArrowKey();

        switch (key) {
            case 72: // Up arrow key
                option = (option == 1) ? 3 : option - 1;
                break;
            case 80: // Down arrow key
                option = (option == 3) ? 1 : option + 1;
                break;
            case 13: // Enter key
                switch (option) {
                    case 1:
                        adminEditUsers();
                        break;
                    case 2:
                        adminViewProducts();
                        break;
                    case 3:
                        std::cout << "Succefully Logged Out."<<std::endl;
                }
                break;
        }
    } while (key != 13 || option != 3);
}

void viewAdmin(){
    openAllFiles();
    system("cls");
    std::cout<<"\n\t\t\t\t\t\tCurrent Users"<<std::endl;
    std::cout<<"\t\t\t\t\t\t==============================================="<<std::endl;

    int counter = 0;

    std::cout<<"\t\t\t\t\t\t No. |        Username       |   Password    |"<<std::endl<<"\t\t\t\t\t\t----------------------------------------------\n";

    for (int x = 0; x < MAX_ROWS; x++)
    {
        if (adminUsernames[x] != "\0")
        {
            counter++;
            std::cout<<"\t\t\t\t\t\t  "<< counter <<"      " << adminUsernames[x]<<adminPasswords[x]<<std::endl;
        }
        
    }

    if (counter == 0)
    {
        std::cout<<"\t\t\t\t\t\tNo record found"<<std::endl;
    }
    
    std::cout<<"\t\t\t\t\t\t==============================================\n";
}