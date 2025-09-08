#include "product.h"
#include "utils.h"
#include "data.h"
#include <iostream>
#include <fstream>
#include <iomanip>

void listProducts(){
    tempProductsData();
    openAllFiles();
    system ("cls");

    std::cout<<"\t\t\t\t\t\tCurrent Products"<<std::endl;
    std::cout<<"\t\t\t\t\t\t====================================================="<<std::endl;

    int counter = 0;

    std::cout<<"\t\t\t\t\t\t No. |   Product Name    |   Price    |  Quantity   |" << "\t\t\t\t\t\t-----------------------------------------------------\\n";

    for (int x = 0; x < MAX_ROWS; x++)
    {
        if (productNames[x] != "\0")
        {
            counter++;
            std::cout<<"\t\t\t\t\t\t  "<< counter << "     "<< productNames[x]<<"        "<<prices[x]<<"            "<< quantities[x]<<std::endl;
        }
        
    }

    if (counter == 0)
    {
        std::cout<<"\t\t\t\t\t\tNo record found"<<std::endl;
    }
    
    std::cout<<"\t\t\t\t\t\t=====================================================\\n";
}

void adminDeleteProduct() {
    tempProductsData();
    listProducts();
    std::string search;
    std::cout << "\t\t\t\t\t\tEnter the product name: ";
    setConsoleColor(2);
    std::cin >> search;
    resetConsoleColor();

    bool productFound = false;
    int index = -1;

    for (int x = 0; x < MAX_ROWS; ++x) {
        if (tempProductNames2[x] == search) {
            productFound = true;
            index = x;

            std::cout << "\t\t\t\t\t\tProduct found:" << std::endl;
            std::cout << "\t\t\t\t\t\tName: ";
            setConsoleColor(2);
            std::cout<< tempProductNames2[x] << std::endl;
            resetConsoleColor();
            std::cout << "\t\t\t\t\t\tPrice: RM";
            setConsoleColor(2);
            std::cout<< tempPrices[x] << std::endl;
            resetConsoleColor();
            std::cout << "\t\t\t\t\t\tQuantity available: ";
            setConsoleColor(2);
            std::cout<< tempQuantities[x] << std::endl;
            resetConsoleColor();

            char confirm;
            std::cout << "\n\t\t\t\t\t\tAre you sure you want to delete this product? (y/n): ";
            setConsoleColor(2);
            std::cin >> confirm;
            resetConsoleColor();

            if (confirm == 'y' || confirm == 'Y') {
                tempProductNames2[x] = "";
                tempPrices[x] = 0.0;
                tempQuantities[x] = 0;

                std::cout << "\t\t\t\t\t\tProduct deleted successfully." << std::endl;

                for (int i = x; i < MAX_ROWS - 1; ++i) {
                    tempProductNames2[i] = tempProductNames2[i + 1];
                    tempPrices[i] = tempPrices[i + 1];
                    tempQuantities[i] = tempQuantities[i + 1];
                }

                std::ofstream file("products.txt");
                for (int i = 0; i < MAX_ROWS - 1; ++i) {
                    if (tempProductNames2[i] != "") {
                        file << tempProductNames2[i] << "," << tempPrices[i] << "," << tempQuantities[i] << std::endl;
                    }
                }
                file.close();
            } else {
                std::cout << "\t\t\t\t\t\tProduct deletion canceled." << std::endl;
            }

            break;
        }
    }

    if (!productFound) {
        std::cout << "\t\t\t\t\t\tProduct not found." << std::endl;
        return;
    }
}

void adminStoreProduct() {
    std::ofstream myfile;
    myfile.open("products.txt");

    for (int x = 0; x < MAX_ROWS; x++) {
        if (tempProductNames2[x] == "\0") {
            break;
        } else {
            myfile << tempProductNames2[x] + "," + std::to_string(tempPrices[x]) + "," + std::to_string(tempQuantities[x]) << std::endl;
        }
    }

    myfile.close();
}

void adminAddProduct() {
    system("cls");
    std::string productName;
    int quantity;
    double price;

    listProducts();

    std::cout << "\t\t\t\t\t\tAdd Product to Stock\n";
    std::cout << "\t\t\t\t\t\tProduct Name: ";
    setConsoleColor(2);
    std::cin >> productName;std::cout<<std::endl;
    resetConsoleColor();
    std::cout << "\t\t\t\t\t\tQuantity: ";
    setConsoleColor(2);
    std::cin >> quantity;std::cout<<std::endl;
    resetConsoleColor();
    std::cout << "\t\t\t\t\t\tPrice: ";
    setConsoleColor(2);
    std::cin >> price;std::cout<<std::endl;
    resetConsoleColor();

    for (int x = 0; x < MAX_ROWS; x++) {
        if (tempProductNames2[x] == "\0") {
            tempProductNames2[x] = productName;
            tempQuantities[x] = quantity;
            tempPrices[x] = price;
            break;
        }
    }
}

void adminEditProduct() {
    tempProductsData();
    listProducts();
    std::string search;
    std::cout << "\t\t\t\t\t\tEnter the product name you want to edit: ";
    setConsoleColor(2);
    std::cin >> search;
    resetConsoleColor();

    bool productFound = false;
    int index = -1;
    for (int x = 0; x < MAX_ROWS; ++x) {
        if (tempProductNames2[x] == search) {
            productFound = true;
            index = x;

            std::cout << "\t\t\t\t\t\tProduct found:" << std::endl;
            std::cout << "\t\t\t\t\t\tName: ";
            setConsoleColor(2);
            std::cout<< tempProductNames2[x] << std::endl;
            resetConsoleColor();
            std::cout << "\t\t\t\t\t\tPrice: RM";
            setConsoleColor(2);
            std::cout<< tempPrices[x] << std::endl;
            resetConsoleColor();
            std::cout << "\t\t\t\t\t\tQuantity available: ";
            setConsoleColor(2);
            std::cout<< tempQuantities[x] << std::endl;
            resetConsoleColor();

            std::cout << "\t\t\t\t\t\tDo you want to edit this product? (Y/N): ";
            char confirmation;
            setConsoleColor(2);
            std::cin >> confirmation;
            resetConsoleColor();

            if (confirmation == 'Y' || confirmation == 'y') {
                std::cout << "\n\t\t\t\t\t\tEnter new details:" << std::endl;
                std::cout << "\t\t\t\t\t\tNew Name: ";
                setConsoleColor(2);
                std::cin >> tempProductNames2[x];
                resetConsoleColor();
                std::cout << "\t\t\t\t\t\tNew Price: RM";
                setConsoleColor(2);
                std::cin >> tempPrices[x];
                resetConsoleColor();
                std::cout << "\t\t\t\t\t\tNew Quantity: ";
                setConsoleColor(2);
                std::cin >> tempQuantities[x];
                resetConsoleColor();

                std::cout << "\t\t\t\t\t\tProduct details updated successfully." << std::endl;

                std::ofstream file("products.txt");

                for (int i = 0; i < MAX_ROWS; ++i) {
                    if (productNames[i] != "\0") {
                        file << tempProductNames2[i] << "," << tempPrices[i] << "," << tempQuantities[i] << std::endl;
                    }
                }

                file.close();
            } else {
                std::cout << "\t\t\t\t\t\tEditing canceled by user." << std::endl;
            }

            break;
        }
    }

    if (!productFound) {
        std::cout << "\t\t\t\t\t\tProduct not found." << std::endl;
        return;
    }
}

void drawAdminViewProducts(int selectedOption, int maxOption) {
    system("cls");
    std::cout << "\t\t\t\t\t\t\t\t===============================" << std::endl;
    std::cout << "\t\t\t\t\t\t\t\t         Products Menu" << std::endl;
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
                std::cout << "Add a Product" << std::endl;
                break;
            case 2:
                std::cout << "Edit a Product" << std::endl;
                break;
            case 3:
                std::cout << "Delete a Product" << std::endl;
                break;
            case 4: 
                std::cout << "Exit to Main Menu" << std::endl;
        }
    }
    resetConsoleColor(); // Reset text color after drawing the menu
    std::cout << "\t\t\t\t\t\t\t\t===============================" << std::endl;
}

void adminViewProducts() {
    int option = 1;
    int key;

    do {

        drawAdminViewProducts(option,4);

        key = getArrowKey();

        switch (key) {
            case 72: // Up arrow key
                option = (option == 1) ? 3 : option - 1;
                break;
            case 80: // Down arrow key
                option = (option == 4) ? 1 : option + 1;
                break;
            case 13: // Enter key
                switch (option) {
                    case 1:
                        adminAddProduct();
                        adminStoreProduct();
                        break;
                    case 2:
                        tempProductsData();
                        adminEditProduct();
                        break;
                    case 3:
                        tempProductsData();
                        adminDeleteProduct();
                        break;
                }
                break;
        }
    } while (key != 13 || option != 4);
}

void viewCart() {
    double overalltotal = 0;
    openCustomerCartData();

    system("cls");

    std::cout << "\t\t\t\t\t\tCurrent Products" << std::endl;
    std::cout << "\t\t\t\t\t\t======================================================" << std::endl;

    int counter = 0;

    std::cout << "\t\t\t\t\t\t No. |   Product Name    |   Quantity    |  Price    |" << "\t\t\t\t\t\t------------------------------------------------------\n";

    for (int x = 0; x < MAX_ROWS; x++) {
        if (tempProductNames[x] != "\0") {
            counter++;
            std::cout << "\t\t\t\t\t\t  " << counter << "     " << tempProductNames[x] << "          " << totalQuantities[x] << "            " << totalPrices[x] << std::endl;

            overalltotal += totalPrices[x];
        }
    }

    if (counter == 0) {
        std::cout << "\t\t\t\t\t\tNo record found" << std::endl;
    }

    std::cout << "\t\t\t\t\t\t======================================================\n";

    if (overalltotal > 0) {
        std::cout << "\n\t\t\t\t\t\tYour overall total for the items you have bought is RM " << overalltotal << ". \n\t\t\t\t\t\tThank you and please come again " << currentUsername << std::endl;

        std::string option;
        std::cout << "\n\t\t\t\t\t\tWould you like to pay in cash or card? : ";
        setConsoleColor(2);
        std::cin >> option;
        resetConsoleColor();
        std::cout << std::endl;


        if (option == "cash" || option == "Cash" || option == "CASH") {
            if (remove(("cart" + currentUsername + ".txt").c_str()) != 0) {
                perror("\t\t\t\t\t\tError deleting file");
            } else {
                puts("\t\t\t\t\t\tFile successfully deleted");
            }

            std::cout << "\t\t\t\t\t\tThank you for your payment in cash. Please come again." << std::endl;
        } else if (option == "card" || option == "Card" || option == "CARD") {
            if (remove(("cart" + currentUsername + ".txt").c_str()) != 0) {
                perror("\t\t\t\t\t\tError deleting file");
            } else {
                puts("\t\t\t\t\t\tFile successfully deleted");
            }
            std::cout << "\t\t\t\t\t\tThank you for your payment with a card. Please come again." << std::endl;
        } else {
            std::cout << "\t\t\t\t\t\tInvalid Payment choice." << std::endl;
        }
    } else {
        std::cout << "\t\t\t\t\t\tYour cart is empty. No payment required." << std::endl;
    }
}

void addToCart() {
    tempProductsData();

    std::string search;
    std::cout << "\t\t\t\t\t\tEnter the product name: ";
    setConsoleColor(2);
    std::cin >> search;
    resetConsoleColor();

    bool productFound = false;
    int index = -1;

    // Search for the product in the array
    for (int x = 0; x < MAX_ROWS; ++x) {
        if (tempProductNames2[x] == search) {
            productFound = true;
            index = x;

            std::cout << "\n\t\t\t\t\t\tProduct found:" << std::endl;
            std::cout << "\t\t\t\t\t\tName: ";
            setConsoleColor(2);
            std::cout << tempProductNames2[x] << std::endl;
            resetConsoleColor();
            std::cout << "\t\t\t\t\t\tPrice: RM ";
            setConsoleColor(2);
            std::cout<< tempPrices[x] << std::endl;
            resetConsoleColor();
            std::cout << "\t\t\t\t\t\tQuantity available: ";
            setConsoleColor(2);
            std::cout<< tempQuantities[x] << std::endl;
            resetConsoleColor();
            break;
        }
    }

    if (!productFound) {
        std::cout << "\n\t\t\t\t\t\tProduct not found." << std::endl;
        return;
    }

    char response;
    double totprice;
    int quantityToBuy;

    std::cout << "\n\t\t\t\t\t\tDo you wish to buy this product? (y/n): ";
    setConsoleColor(2);
    std::cin >> response;
    resetConsoleColor();

    if (response == 'y' || response == 'Y') {
        std::cout << "\t\t\t\t\t\tHow much would you like to buy? Enter quantity: ";
        setConsoleColor(2);
        std::cin >> quantityToBuy;
        resetConsoleColor();

        if (quantityToBuy > 0 && quantityToBuy <= tempQuantities[index]) {
            tempQuantities[index] -= quantityToBuy;

            std::cout << "\t\t\t\t\t\tPurchase successful. Added " << quantityToBuy << " " << search << " to your cart." << std::endl;

            totprice = tempPrices[index] * quantityToBuy;

            // Find an empty slot in the cart and update values
            int cartIndex = -1;
            for (int x = 0; x < MAX_ROWS; x++) {
                if (currentUsername != "" && totalQuantities[x] == 0) {
                    cartIndex = x;
                    totalQuantities[x] = quantityToBuy;
                    totalPrices[x] = totprice;
                    break;  // Exit the loop after updating the values
                }
            }

            // Check if an empty slot was found in the cart
            if (cartIndex != -1) {
                updateProductsFile();  // Assuming this function writes updated product information to a file

                std::ofstream myfile;
                myfile.open("cart" + currentUsername + ".txt", std::ios::app);

                // Write information to the cart file
                myfile << search << "," << totalQuantities[cartIndex] << "," << totalPrices[cartIndex] << std::endl;
                myfile.close();
            } else {
                std::cout << "\t\t\t\t\t\tError: Cart is full. Purchase unsuccessful." << std::endl;
                // Roll back the quantity update in the products array
                tempQuantities[index] += quantityToBuy;
            }
        } else {
            std::cout << "\t\t\t\t\t\tInvalid quantity. Purchase unsuccessful." << std::endl;
        }
    } else {
        std::cout << "\t\t\t\t\t\tProduct not purchased." << std::endl;
    }

    system("cls");
}
