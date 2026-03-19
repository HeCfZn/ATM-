#ifndef USER_H
#define USER_H

#include <string>
#include <fstream>
using namespace std;
class User {
private:
    std::string accountNumber;
    std::string name;
    std::string idNumber;
    std::string password;
    double balance;

public:
    // 构造函数
    User(std::string accNum = "", std::string uname = "", std::string id = "", std::string pwd = "", double bal = 0.0);

    // 验证密码
    bool verifyPassword(std::string inputPassword);
    void transfer(User &targetUser, double amount); // 声明转账函数
    // 获取余额
    double getBalance() const;

    // 取款
    bool withdraw(double amount);

    // 存款
    void deposit(double amount);

    // 修改密码
    void changePassword(std::string newPassword);

    // 获取账号
    std::string getAccountNumber() const;

    // 获取身份证号
    std::string getIdNumber() const;  

    // 从文件加载用户数据
    void loadFromFile(std::ifstream &file);

    // 保存用户数据到文件
    void saveToFile(std::ofstream &file) const;

    //获取姓名
    std::string getName() const;  
};

#endif
