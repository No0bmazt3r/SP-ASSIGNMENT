#include "utils.h"
#include "data.h"
#include <iostream>
#include <fstream>
#include <termios.h>
#include <unistd.h>

void setConsoleColor(int color) {
    // ANSI escape codes for colors
    switch (color) {
        case 2: // Green
            std::cout << "\033[32m";
            break;
        case 4: // Red
            std::cout << "\033[31m";
            break;
        case 15: // White
            std::cout << "\033[37m";
            break;
        case 240:
            std::cout << "\033[47m";
            break;
        default:
            std::cout << "\033[0m";
            break;
    }
}

void resetConsoleColor() {
    std::cout << "\033[0m";
}

char getch() {
    char buf = 0;
    struct termios old = {0};
    if (tcgetattr(0, &old) < 0)
        perror("tcsetattr()");
    old.c_lflag &= ~ICANON;
    old.c_lflag &= ~ECHO;
    old.c_cc[VMIN] = 1;
    old.c_cc[VTIME] = 0;
    if (tcsetattr(0, TCSANOW, &old) < 0)
        perror("tcsetattr ICANON");
    if (read(0, &buf, 1) < 0)
        perror("read()");
    old.c_lflag |= ICANON;
    old.c_lflag |= ECHO;
    if (tcsetattr(0, TCSADRAIN, &old) < 0)
        perror("tcsetattr ~ICANON");
    return (buf);
}

int getArrowKey() {
    int ch = getch();
    if (ch == 27) { // Arrow key
        getch(); // Skip the [
        switch (getch()) {
            case 'A':
                return 72; // Up
            case 'B':
                return 80; // Down
            case 'C':
                return 77; // Right
            case 'D':
                return 75; // Left
        }
    }
    return ch;
}

void openProducts() {
    std::string line;
    std::ifstream file("products.txt");

    if (file.is_open()) {
        int counter = 0;
        while (getline(file, line)) {
            size_t pos1 = line.find(',');
            size_t pos2 = line.find(',', pos1 + 1);

            if (pos1 != std::string::npos && pos2 != std::string::npos) {
                std::string productName = line.substr(0, pos1);
                double price = std::stod(line.substr(pos1 + 1, pos2 - pos1));
                int quantity = std::stoi(line.substr(pos2 + 1));

                if (productName.length() < 15) {
                    int spacesToAdd = 15 - productName.length();
                    for (int i = 0; i < spacesToAdd; ++i) {
                        productName += " ";
                    }
                }

                if (quantity > 0) {
                    if (counter < MAX_ROWS) {
                        productNames[counter] = productName;
                        prices[counter] = price;
                        quantities[counter] = quantity;
                        counter++;
                    } else {
                        std::cout << "Warning: Maximum number of products reached." << std::endl;
                    }
                }
            }
        }
        file.close();
    } else {
        std::cout << "File is not open" << std::endl;
    }
}

void openAdminFile() {
    std::string line;
    std::ifstream file("admin.txt");

    if (file.is_open()) {
        int counter = 0;
        while (getline(file, line)) {
            size_t pos = line.find(',');
            if (pos != std::string::npos) {
                std::string username = line.substr(0, pos);
                std::string password = line.substr(pos + 1);

                if (username.length() < 25) {
                    int spacesToAdd = 25 - username.length();
                    for (int i = 0; i < spacesToAdd; ++i) {
                        username += " ";
                    }
                }

                if (counter < MAX_ROWS) {
                    adminUsernames[counter] = username;
                    adminPasswords[counter] = password;
                    counter++;
                } else {
                    std::cout << "Warning: Maximum number of users reached." << std::endl;
                    break;
                }
            }
        }
        file.close();
    } else {
        std::cout << "File is not open" << std::endl;
    }
}

void openUserFile() {
    std::string line;
    std::ifstream file("users.txt");

    if (file.is_open()) {
        int counter = 0;
        while (getline(file, line)) {
            size_t pos = line.find(',');
            if (pos != std::string::npos) {
                std::string username = line.substr(0, pos);
                std::string password = line.substr(pos + 1);

                if (username.length() < 25) {
                    int spacesToAdd = 25 - username.length();
                    for (int i = 0; i < spacesToAdd; ++i) {
                        username += " ";
                    }
                }

                if (counter < MAX_ROWS) {
                    usernames[counter] = username;
                    passwords[counter] = password;
                    counter++;
                } else {
                    std::cout << "Warning: Maximum number of users reached." << std::endl;
                    break;
                }
            }
        }
        file.close();
    } else {
        std::cout << "File is not open" << std::endl;
    }
}

void openAllFiles() {
    openProducts();
    openAdminFile();
    openUserFile();
}

void tempProductsData() {
    std::string line;
    std::ifstream file("products.txt");

    if (file.is_open()) {
        std::ofstream tempFile("temp_products.txt");
        if (tempFile.is_open()) {
            int counter = 0;
            while (getline(file, line)) {
                size_t pos1 = line.find(',');
                size_t pos2 = line.find(',', pos1 + 1);

                if (pos1 != std::string::npos && pos2 != std::string::npos) {
                    std::string productName = line.substr(0, pos1);
                    double price = std::stod(line.substr(pos1 + 1, pos2 - pos1));
                    int quantity = std::stoi(line.substr(pos2 + 1));

                    if (quantity > 0) {
                        if (counter < MAX_ROWS) {
                            tempProductNames2[counter] = productName;
                            tempPrices[counter] = price;
                            tempQuantities[counter] = quantity;
                            counter++;
                        } else {
                            std::cout << "Warning: Maximum number of products reached." << std::endl;
                        }
                    }
                }
            }

            for (int i = 0; i < counter; ++i) {
                tempFile << tempProductNames2[i] << "," << tempPrices[i] << "," << tempQuantities[i] << std::endl;
            }

            if (counter == 0) {
                std::cout << "No record found" << std::endl;
            }

            tempFile.close();
        } else {
            std::cout << "Temporary file is not open" << std::endl;
        }

        file.close();

        remove("products.txt");
        rename("temp_products.txt", "products.txt");
    } else {
        std::cout << "File is not open" << std::endl;
    }
}

void tempCustomerUser() {
    std::string line;
    std::ifstream file("users.txt");

    if (file.is_open()) {
        int counter = 0;
        while (getline(file, line)) {
            size_t pos = line.find(',');
            if (pos != std::string::npos) {
                std::string username = line.substr(0, pos);
                std::string password = line.substr(pos + 1);

                if (counter < MAX_ROWS) {
                    tempUsernames[counter] = username;
                    tempPasswords[counter] = password;
                    counter++;
                } else {
                    std::cout << "Warning: Maximum number of users reached." << std::endl;
                    break;
                }
            }
        }
        file.close();
    } else {
        std::cout << "File is not open" << std::endl;
    }
}

void updateProductsFile() {
    std::ofstream myfile;
    myfile.open("products.txt");

    for (int x = 0; x < MAX_ROWS; x++) {
        if (productNames[x] != "\0") {
            myfile << tempProductNames2[x] << "," << tempPrices[x] << "," << tempQuantities[x] << std::endl;
        }
    }

    myfile.close();
}

void openCustomerCartData() {
    std::string line;
    std::ifstream file("cart" + currentUsername + ".txt");

    if (file.is_open()) {
        int counter = 0;
        while (getline(file, line)) {
            size_t pos1 = line.find(',');
            size_t pos2 = line.find(',', pos1 + 1);

            if (pos1 != std::string::npos && pos2 != std::string::npos) {
                std::string productName = line.substr(0, pos1);
                int quantity = std::stoi(line.substr(pos1 + 1, pos2 - pos1));
                double price = std::stod(line.substr(pos2 + 1));

                if (productName.length() < 15) {
                    int spacesToAdd = 15 - productName.length();
                    for (int i = 0; i < spacesToAdd; ++i) {
                        productName += " ";
                    }
                }

                if (counter < MAX_ROWS) {
                    tempProductNames[counter] = productName;
                    totalQuantities[counter] = quantity;
                    totalPrices[counter] = price;
                    counter++;
                } else {
                    std::cout << "Warning: Maximum number of products reached." << std::endl;
                    break;
                }
            }
        }
        file.close();
    } else {
        std::cout << "File is not open" << std::endl;
    }
}

void checkFiles() {
    std::ifstream file;
    file.open("users.txt");
    if (!file.is_open()) {
        std::ofstream newFile("users.txt");
    }
    file.close();

    file.open("products.txt");
    if (!file.is_open()){
        std::ofstream newfile("products.txt");
    }
    file.close();

    file.open("admin.txt");
    if (!file.is_open()){
        std::ofstream newfile("admin.txt");
        newfile << "admin,admin123"<< std::endl;
    }
    file.close();

    file.open("totalsales.txt");
    if (!file.is_open()){
        std::ofstream newfile("totalsales.txt");
    }
    file.close();
}