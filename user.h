#ifndef USER_H
#define USER_H

#include <string>

void login();
void signUp();
void store();
bool usernameExists(const std::string& username);
int findUser(const std::string& username);
void customer();
void admin();
void viewUsers();
void editUser();
void adminDeleteUser();
void adminEditUsers();

#endif