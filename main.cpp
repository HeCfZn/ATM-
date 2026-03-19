#include <iostream>
#include "ATM.h"
#include "User.h"
using namespace std;
int main() {
    ATM atm("users.txt");  // 指定保存用户数据的文件
    
    int option;
    cout << "Wellcome to GACF bank's ATM system" << endl;
    cout << "1.creat an accout (contains surprises)" << endl;
    cout << "2.log in" << endl;
    cout << "3.search my account  (remember it!!!)\n";
    cout << "Choose what do you want to do: ";
    cin >> option;

    if (option == 1) {
        atm.createAccount();  // 开卡操作
    } else if (option == 2) {
        string accountNumber;
        cout << "Please cin your account:";
        cin >> accountNumber;
        atm.insertCard(accountNumber);  // 插卡操作
        atm.showMenu();
    } 
    else if (option == 3){
        atm.searchAccount();
    }
    else {
        cout << "Account does not exist,please check your cin or create an account." << endl;
    }
    return 0;
}
