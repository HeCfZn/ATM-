#include "User.h"
#include <iostream>

using namespace std;

User::User(string accNum, string uname, string id, string pwd, double bal)
    : accountNumber(accNum), name(uname), idNumber(id), password(pwd), balance(bal) {}

bool User::verifyPassword(string inputPassword) {
    return inputPassword == password;
}

double User::getBalance() const {
    return balance;
}

bool User::withdraw(double amount) {
    if (amount > balance || amount <= 0 || ((int)amount % 100 != 0)) {
        cout << "Error,check your balance or your cin amount." << endl;
        return false;
    }
    balance -= amount;
    cout << "withdraw cash successfully" << amount << " yuan. Current balance " << balance << " yuan." << endl;
    return true;
}

void User::deposit(double amount) {
    if (amount > 0) {
        balance += amount;
        cout << "save successfully" << amount << " yuan. Current balance " << balance << " yuan." << endl;
    } else {
        cout << "Error,check your cin amount." << endl;
    }
}

void User::changePassword(string newPassword) {
    password = newPassword;
}

string User::getAccountNumber() const {
    return accountNumber;
}

void User::saveToFile(ofstream &file) const {
    file << accountNumber << " " << name << " " << idNumber << " " << password << " " << balance << endl;
}

void User::loadFromFile(ifstream &file) {
    file >> accountNumber >> name >> idNumber >> password >> balance;
}
string User::getIdNumber() const {
    return idNumber;  
}
void User::transfer(User &targetUser, double amount) {
    if (amount > 0 && amount <= balance) {
        balance -= amount;
        targetUser.deposit(amount);
        cout << "transfer cash successfully " << amount << " yuan. Current balance " << balance << " yuan." << endl;
    } else {
        cout << "Error,check your balance or your cin amount." << endl;
    }
}
std::string User::getName() const {
    return name;
}
