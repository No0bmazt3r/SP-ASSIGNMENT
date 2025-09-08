#include "user.h"
#include "utils.h"
#include "data.h"
#include "product.h"
#include <iostream>
#include <fstream>
#include <iomanip>

void login() {
    std::string username, password;

    std::cout << "\n\t\t\t\t\t\tUsername: ";
    setConsoleColor(2);
    std::cin >> username; std::cout << std::endl;
    resetConsoleColor();
    std::cout << "\t\t\t\t\t\tPassword: "; 
    setConsoleColor(2);
    std::cin >> password; std::cout << std::endl;
    resetConsoleColor();

    bool isUser = false;
    bool isAdmin = false;

    std::ifstream userFile("users.txt");
    if (userFile.is_open()) {
        std::string line;
        while (getline(userFile, line)) {
            size_t pos = line.find(',');
            if (pos != std::string::npos) {
                std::string storedUsername = line.substr(0, pos);
                std::string storedPassword = line.substr(pos + 1);
                if (username == storedUsername && password == storedPassword) {
                    isUser = true;
                    currentUsername = username;
                    break;
                }
            }
        }
        userFile.close();
    } else {
        std::cout << "Unable to open user file." << std::endl;
        return;
    }

    std::ifstream adminFile("admin.txt");
    if (adminFile.is_open()) {
        std::string line;
        while (getline(adminFile, line)) {
            size_t pos = line.find(',');
            if (pos != std::string::npos) {
                std::string storedUsername = line.substr(0, pos);
                std::string storedPassword = line.substr(pos + 1);
                if (username == storedUsername && password == storedPassword) {
                    isAdmin = true;
                    currentUsername = username;
                    break;
                }
            }
        }
        adminFile.close();
    } else {
        std::cout << "Unable to open admin file." << std::endl;
        return;
    }

    if (isUser) {
        customer();
    } else if (isAdmin) {
        admin();  
    } else {
        std::cout << "\t\t\t\t\t\tInvalid username or password" << std::endl;
    }
}

void store() {
    tempCustomerUser();
    std::ofstream myfile;
    myfile.open("users.txt");

    for (int x = 0; x < MAX_ROWS; x++) {
        if (tempUsernames[x] == "\0") {
            break;
        } else {
            myfile << tempUsernames[x] + "," + tempPasswords[x] << std::endl;
        }
    }

    myfile.close();
}

bool usernameExists(const std::string& username) {
    for (int x = 0; x < MAX_ROWS; x++) {
        if (tempUsernames[x] == username) {
            return true;  // Username already exists
        }
    }
    return false;  // Username does not exist
}

int findUser(const std::string& username) {
    for (int x = 0; x < MAX_ROWS; x++) {
        if (tempUsernames[x] == username) {
            return x;  // Return the index of the user
        }
    }
    return -1;  // User not found
}

void signUp() {
    tempCustomerUser();
    system("cls");
    std::string username, password;
    
    std::cout << "\t\t\t\t\t\tHello and welcome to C-Stock Market Sign Up Page" << std::endl;
    std::cout << "\t\t\t\t\t\tPlease enter your Username: ";
    setConsoleColor(2);
    std::cin >> username;
    resetConsoleColor();
    
    // Check if the username already exists
    if (usernameExists(username)) {
        std::cout << "\n\t\t\t\t\t\tUsername already exists. Please choose a different one." << std::endl;
        return;  // Exit the function
    }

    std::cout << "\n\t\t\t\t\t\tPlease enter your Password: ";
    setConsoleColor(2);
    std::cin >> password;
    resetConsoleColor();
    std::cout << std::endl;

    // Find the first available slot and store the new user's information
    for (int x = 0; x < MAX_ROWS; x++) {
        if (tempUsernames[x] == "\0") {
            tempUsernames[x] = username;
            tempPasswords[x] = password;
            break;
        }
    }
}

void drawCustomerMenu(int selectedOption, int maxOption) {
    system("cls");
    std::cout << "\t\t\t\t\t\t\t\t===============================" << std::endl;
    std::cout << "\t\t\t\t\t\t\t\t         Customer Menu" << std::endl;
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
                std::cout << "Add to Cart" << std::endl;
                break;
            case 2:
                std::cout << "View Cart" << std::endl;
                break;
            case 3:
                std::cout << "Log Out" << std::endl;
                break;
        }
    }
    resetConsoleColor(); // Reset text color after drawing the menu
    std::cout << "\t\t\t\t\t\t\t\t===============================" << std::endl;
}

void customer() {
    int option = 1;
    int key;

    do {
        drawCustomerMenu(option,3);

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
                        system("cls");
                        listProducts();
                        addToCart();
                        break;
                    case 2:
                        system("cls");
                        viewCart();
                        break;
                    case 3:
                        std::cout << "\n\t\t\t\t\t\t\t\t\tLogging out. Goodbye!" << std::endl;
                        break;
                }
                break;
        }
    } while (key != 13 || option != 3);
}

void adminDeleteUser(){
    tempCustomerUser();

    std::string search;
    std::cout << "\t\t\t\t\t\tEnter the username to be deleted: ";
    setConsoleColor(2);
    std::cin >> search;
    resetConsoleColor();

    bool userFound = false;
    int index = -1;

    for (int x = 0; x < MAX_ROWS; ++x) {
        if (tempUsernames[x] == search) {
            userFound = true;
            index = x;

            std::cout << "\t\t\t\t\t\tUser found:" << std::endl;
            std::cout << "\t\t\t\t\t\tUsername: ";
            setConsoleColor(2);
            std::cout<< tempUsernames[x] << std::endl;
            resetConsoleColor();
            std::cout << "\t\t\t\t\t\tPassword: ";
            setConsoleColor(2);
            std::cout<< tempPasswords[x] << std::endl;
            resetConsoleColor();

            char confirm;
            std::cout << "\n\t\t\t\t\t\tAre you sure you want to delete this user? (y/n): ";
            setConsoleColor(2);
            std::cin >> confirm;
            resetConsoleColor();

            if (confirm == 'y' || confirm == 'Y') {
                tempUsernames[x] = "";
                tempPasswords[x] = "";

                std::cout << "\t\t\t\t\t\tUser deleted successfully." << std::endl;

                for (int i = x; i < MAX_ROWS - 1; ++i) {
                    tempUsernames[i] = tempUsernames[i + 1];
                    tempPasswords[i] = tempPasswords[i + 1];
                }

                std::ofstream file("users.txt");
                for (int i = 0; i < MAX_ROWS - 1; ++i) {
                    if (tempUsernames[i] != "") {
                        file << tempUsernames[i] << "," << tempPasswords[i] << std::endl;
                    }
                }
                file.close();
            } else {
                std::cout << "\t\t\t\t\t\tUser deletion canceled." << std::endl;
            }

            break;
        }
    }

    if (!userFound) {
        std::cout << "\t\t\t\t\t\tUser not found." << std::endl;
        return;
    }
}

void viewUsers(){
    openAllFiles();
    system("cls");
    std::cout<<"\n\t\t\t\t\t\tCurrent Users"<<std::endl;
    std::cout<<"\t\t\t\t\t\t=============================================="<<std::endl;

    int counter = 0;

    std::cout<<"\t\t\t\t\t\t No. |        Username       |   Password    |" << std::endl;
    std::cout<<"\t\t\t\t\t\t----------------------------------------------\n";

    for (int x = 0; x < MAX_ROWS; x++)
    {
        if (usernames[x] != "\0")
        {
            counter++;
            std::cout<<"\t\t\t\t\t\t  "<< counter <<"      " << usernames[x]<<passwords[x]<<std::endl;
        }
        
    }

    if (counter == 0)
    {
        std::cout<<"\t\t\t\t\t\tNo record found"<<std::endl;
    }
    
    std::cout<<"\t\t\t\t\t\t==============================================\n";
    
}

void editUser() {
    tempCustomerUser();
    std::string search;
    char decision;
    std::cout << "\t\t\t\t\t\tEnter the user you wish to update details: ";
    setConsoleColor(2);
    std::cin >> search;
    resetConsoleColor();
    bool userFound = false;
    int index = -1;

    for (int x = 0; x < MAX_ROWS; ++x) {
        if (tempUsernames[x] == search) {
            userFound = true;
            index = x;
            system("cls");
            std::cout << "\t\t\t\t\t\tUser found:" << std::endl;
            std::cout << "\t\t\t\t\t\tName: ";
            setConsoleColor(2);
            std::cout<< tempUsernames[x] << std::endl;
            resetConsoleColor();
            std::cout << "\t\t\t\t\t\tPassword: ";
            setConsoleColor(2);
            std::cout<< tempPasswords[x] << std::endl;
            resetConsoleColor();

            std::cout << "\t\t\t\t\t\tDo you wish to update the user details??? (y/n): ";
            setConsoleColor(2);
            std::cin >> decision;
            resetConsoleColor();
            std::cout << std::endl;

            if (decision == 'y' || decision == 'Y') {
                std::cout << "\n\t\t\t\t\t\tEnter new details:" << std::endl;
                std::cout << "\t\t\t\t\t\tNew Name: ";
                setConsoleColor(2);
                std::cin >> tempUsernames[x];
                resetConsoleColor();  

                std::cout << "\t\t\t\t\t\tNew Password: ";
                setConsoleColor(2);
                std::cin >> tempPasswords[x];
                resetConsoleColor();  

                std::cout << "\t\t\t\t\t\tUser details updated successfully." << std::endl;

                std::ofstream file("users.txt");

                for (int x = 0; x < MAX_ROWS; ++x) {
                    if (usernames[x] != "\0") {
                        file << tempUsernames[x] << "," << tempPasswords[x] << std::endl;
                    }
                }

                file.close();
            }

            break;
        }
    }

    if (!userFound) {
        std::cout << "\t\t\t\t\t\tUser not found." << std::endl;
    }
}

