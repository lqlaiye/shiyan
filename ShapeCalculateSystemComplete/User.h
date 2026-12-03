#pragma once
// 用户结构和用户管理

#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

struct User
{
    string username;
    string passwordHash;
    string nickname;
    string createdAt;
    string lastLoginAt;
    int loginCount = 0;
    bool active = true;
};

class UserManager
{
public:
    explicit UserManager(const string& filePath = "data/users.dat");

    bool load();
    bool save() const;

    bool registerUser(const string& username,
                      const string& password,
                      const string& nickname,
                      string& error);

    bool login(const string& username,
               const string& password,
               string& error);

    void logout();
    bool isLoggedIn() const;
    string currentUsername() const;
    const User& currentUser() const;
    bool isAdmin() const;

    bool changePassword(const string& oldPassword,
                        const string& newPassword,
                        string& error);

    bool resetPassword(const string& username,
                       const string& newPassword,
                       string& error);

    bool deleteUser(const string& username,
                    string& error);

    bool setUserActive(const string& username,
                       bool active,
                       string& error);

    bool getUser(const string& username, User& out) const;
    vector<User> listUsers() const;
    bool exists(const string& username) const;
    int userCount() const;

    static string normalizeUsername(const string& username);
    static string hashPassword(const string& username,
                               const string& password);
    static bool validateUsername(const string& username, string& error);
    static bool validatePassword(const string& password, string& error);

    const string& getFilePath() const;

private:
    string m_filePath;

    unordered_map<string, User> m_users;

    string m_currentUsername;
    bool m_dirty = false;

    void ensureDefaultAdmin();
};
