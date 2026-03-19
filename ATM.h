#ifndef ATM_H
#define ATM_H

#include <vector>
#include "User.h"  // 需要包含User类
using namespace std;
class ATM {
private:
    User *currentUser;              // 当前用户
    std::vector<User> users;        // 用户列表
    std::string filename;           // 用户数据保存的文件名

public:
    // 构造函数
    ATM(std::string file);

    // 析构函数
    ~ATM();

    // 插卡功能
    void insertCard(std::string accountNumber);

    // 显示菜单
    void showMenu();

    // 余额查询
    void balanceInquiry();

    // 取款功能
    void withdrawal();

    // 存款功能
    void deposit();

    // 转账功能
    void transfer();

    // 修改密码功能
    void changePassword();

    // 退卡功能
    void ejectCard();

    // 创建新账户
    void createAccount();

    // 从文件加载用户数据
    void loadUsers();

    // 保存用户数据到文件
    void saveUsers();


    //使用身份证号和名字查找账号
    User* findAccountByIdAndName(const std::string& idNumber, const std::string& name);

    // 自动生成账户号
    std::string generateAccountNumber();

    // 查找账户
    void searchAccount(); 
};

#endif
