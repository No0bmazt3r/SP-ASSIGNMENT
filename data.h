#ifndef DATA_H
#define DATA_H

#include <string>

const int MAX_ROWS = 50;

extern std::string usernames[MAX_ROWS];
extern std::string passwords[MAX_ROWS];
extern std::string adminUsernames[MAX_ROWS];
extern std::string adminPasswords[MAX_ROWS];
extern std::string currentUsername;
extern std::string productNames[MAX_ROWS];
extern int quantities[MAX_ROWS];
extern double prices[MAX_ROWS];
extern int totalQuantities[MAX_ROWS];
extern double totalPrices[MAX_ROWS];
extern std::string tempProductNames[MAX_ROWS];
extern std::string tempUsernames[MAX_ROWS];
extern std::string tempPasswords[MAX_ROWS];
extern std::string tempProductNames2[MAX_ROWS];
extern int tempQuantities[MAX_ROWS];
extern double tempPrices[MAX_ROWS];

#endif