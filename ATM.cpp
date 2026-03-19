#include <bits/stdc++.h>
#include "ATM.h"
using namespace std;

ATM::ATM(string file) : currentUser(nullptr), filename(file) {
    loadUsers();  // 启动时加载用户数据
}

ATM::~ATM() {
    saveUsers();  // 程序结束时保存用户数据
}

    string ATM::generateAccountNumber() {
    stringstream ss;
    time_t now = time(0);
    ss << setw(19) << setfill('0') << now;
    return ss.str();
}

void ATM::createAccount() {
    string name, idNumber, password, confirmPassword;
    std::cout << "Please cin your name:";
    std::cin >> name;
    bool idExists = false;
    do {
        std::cout << "Please enter your ID number (18 digits): ";
        std::cin >> idNumber;
        if (idNumber.length() != 18 || !all_of(idNumber.begin(), idNumber.end(), ::isdigit)) {
            std::cout << "Error: ID number must be 18 digits long and contain only numbers." << std::endl;
            continue;
        }
        bool idExists = false;
        for (const auto& user : users) {
            if (user.getIdNumber() == idNumber) {
                idExists = true;
                break;
            }
        }
        if (idExists) {
            std::cout << "Error: This ID number has already been used." << std::endl;
        }

    } while (idNumber.length() != 18 || !all_of(idNumber.begin(), idNumber.end(), ::isdigit) || idExists);

    do {
        std::cout << "Please enter your password (6 characters): ";
        std::cin >> password;
        if (password.length() != 6) {
            std::cout << "Error: Password must be 6 characters long." << std::endl;
            continue;
        }
        std::cout << "Please cin your password again:";
        std::cin >> confirmPassword;
        if (password != confirmPassword) {
            std::cout << "You have cined different password,please check and try again." << std::endl;
        }
    } while (password != confirmPassword);

    string accountNumber = generateAccountNumber();
    double initialBalance = 10000;

    User newUser(accountNumber, name, idNumber, password, initialBalance);
    users.push_back(newUser);

    std::cout << "Congratulations!To express our sincerely Wellcome,GACF bank saves 10000yuan in your card.Your new account is:" << accountNumber<<"Please remember it."<< std::endl ;
    std::cout << "Press Enter to exit.";
    std::cin.ignore();
    std::cin.get();
    showMenu();
}

void ATM::insertCard(string accountNumber) {
    for (User &user : users) {
        if (user.getAccountNumber() == accountNumber) {
            currentUser = &user;
            int attempts = 3;
            while (attempts > 0) {
                string password;
                std::cout << "Please cin your password:";
                std::cin >> password;
                if (currentUser->verifyPassword(password)) {
                    std::cout << "Log in successfully!Wellcome" << std::endl;
                    return;
                } else {
                    attempts--;
                    std::cout << "Wrong password.You still have " << attempts <<"chance" <<std::endl;
                }
            }
            std::cout << "The card is locked,please connect with GACF bank.(email:hecfzn.official@gmail.com)" << std::endl;
            currentUser = nullptr;
            return;
        }
    }
    std::cout << "Account does not exist,please create an account." << std::endl;
}

void ATM::showMenu() {
    if (currentUser == nullptr) {
        std::cout << "Please log in first." << std::endl;
        return;
    }

    int choice;
    do {
        std::cout << "\n===========================\n";
        std::cout << "1. check my balance  (wish you a rich life:)\n";
        std::cout << "2. withdraw cash  (watch out for thieves)\n";
        std::cout << "3. save money  (the way to be a billionaire)\n";
        std::cout << "4. transfer accounts  (are you going to express your love to sb.?)\n";
        std::cout << "5. change passwords\n";
        std::cout << "6. leave  (QAQ)\n";
        std::cout << "If you forget your passwords,please connect with GACF bank.(email:hecfzn.official@gmail.com)\n";
        std::cout << "===========================\n";
        std::cout << "Choose what do you want to do: ";
        std::cin >> choice;

        switch (choice) {
        case 1:
            balanceInquiry();
            break;
        case 2:
            withdrawal();
            break;
        case 3:
            deposit();
            break;
        case 4:
            transfer();
            break;
        case 5:
            changePassword();
            break;
        case 6:
            ejectCard();
            break;
        default:
            std::cout << "404 not found,please check your chose again" << std::endl;
        }
    } while (choice != 6);
}

void ATM::balanceInquiry() {
    std::cout << "current balance" << currentUser->getBalance() << "yuan (a good number)" << std::endl;
}

void ATM::withdrawal() {
    double amount;
    std::cout << "please cin the amount to withdraw(the multiple of 100): ";
    std::cin >> amount;
    currentUser->withdraw(amount);
}

void ATM::deposit() {
    double amount;
    std::cout << "please cin the amount to save money:";
    std::cin >> amount;
    currentUser->deposit(amount);
}

void ATM::transfer() {
    string targetAccount,confirmtargetAccount;
        do {
        std::cout << "please cin the transfer accounts:";
        std::cin >> targetAccount;
        std::cout << "Please cin your transfer accounts again:";
        std::cin >> confirmtargetAccount;
        if (targetAccount != confirmtargetAccount) {
            std::cout << "You have cined different transfer accounts,please check and try again." << std::endl;
        }
    } while (targetAccount != confirmtargetAccount);


    User *targetUser = nullptr;
    for (User &user : users) {
        if (user.getAccountNumber() == targetAccount) {
            targetUser = &user;
            break;
        }
    }

    if (targetUser == nullptr) {
        cout << "404 not found,please check your transfer account again" << std::endl;
        return;}
    

    double amount;
    std::cout << "please cin the amount to transfer(the multiple of 100): ";
    std::cin >> amount;
    currentUser->transfer(*targetUser, amount);
}

void ATM::changePassword() {
    string newPassword, confirmPassword;
   do {
        cout << "Please cin your newpassword:(6 characters): ";
        cin >> newPassword;
        if (newPassword.length() != 6) {
            cout << "Error: Password must be 6 characters long." << std::endl;
            continue;
        }
        cout << "Please cin your newPassword again:";
        cin >> confirmPassword;
        if (newPassword == confirmPassword) {
        currentUser->changePassword(newPassword);
        cout << "You have changed password successfully." << std::endl;
        }
        else {
        cout << "You have cined different password,please check and try again."<< std::endl;
        }
    } while (newPassword!= confirmPassword);

}
    
void ATM::ejectCard() {
    cout << "You have left successfully,thanks for choosing GACF bank.If you have any advises,please connect with GACF bank.(email:hecfzn.official@gmail.com)" << std::endl;
    currentUser = nullptr;
}

void ATM::loadUsers() {
    ifstream file(filename);
    if (file.is_open()) {
        while (!file.eof()) {
            User user;
            user.loadFromFile(file);
            if (!file.eof()) {
                users.push_back(user);
            }
        }
        file.close();
    } else {
        cout << "404 not found,please connect with GACF bank.(email:hecfzn.official@gmail.com)" << std::endl;
    }
}

void ATM::saveUsers() {
    ofstream file(filename);
    if (file.is_open()) {
        for (const User &user : users) {
            user.saveToFile(file);
        }
        file.close();
    } else {
        cout << "404 not found,please connect with GACF bank.(email:hecfzn.official@gmail.com)" << std::endl;
    }
}
User* ATM::findAccountByIdAndName(const std::string& idNumber, const std::string& name) {
    for (auto& user : users) {
        if (user.getIdNumber() == idNumber && user.getName() == name) {
            return &user;
        }
    }
    return nullptr;
}
void ATM::searchAccount() {
    std::string idNumber, name;
    cout << "Please cin ID number: ";
    cin >> idNumber;
    cout << "Please cin name: ";
    cin >> name;

    User* user = findAccountByIdAndName(idNumber, name);
    if (user) {
        cout << "Account found: " << user->getAccountNumber()<<"remember it!!!" << std::endl;
    } else {
        cout << "404 not found,please connect with GACF bank.(email:hecfzn.official@gmail.com)" << std::endl;
    }
    cout << "Press Enter to exit.";
    cin.ignore();
    cin.get();
    showMenu();
}
