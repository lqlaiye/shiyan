// 用户管理的实现

#include "User.h"
#include "Utility.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <sstream>

using namespace std;

namespace
{
    const char* const DEFAULT_ADMIN_NAME = "admin";
    const char* const DEFAULT_ADMIN_PASSWORD = "admin123";
    const char* const DEFAULT_ADMIN_NICKNAME = "系统管理员";
}

UserManager::UserManager(const string& filePath)
    : m_filePath(filePath)
{
}

bool UserManager::load()
{
    m_users.clear();
    m_currentUsername.clear();
    m_dirty = false;

    ifstream in(m_filePath);
    if (!in)
    {
        ensureDefaultAdmin();
        return save();
    }

    string line;
    while (getline(in, line))
    {
        if (line.empty() || line.front() == '#') continue;

        istringstream iss(line);
        char tag = 0;
        if (!(iss >> tag) || tag != 'U') continue;

        User user;
        int active = 1;
        if (!(iss >> quoted(user.username)
                  >> quoted(user.passwordHash)
                  >> quoted(user.nickname)
                  >> quoted(user.createdAt)
                  >> quoted(user.lastLoginAt)
                  >> user.loginCount
                  >> active))
        {
            continue;
        }

        user.username = normalizeUsername(user.username);
        user.active = (active != 0);
        if (!user.username.empty())
        {
            m_users[user.username] = user;
        }
    }

    if (m_users.empty())
    {
        ensureDefaultAdmin();
    }

    if (m_dirty)
    {
        return save();
    }
    return true;
}

bool UserManager::save() const
{
    if (!util::ensureParentDirectory(m_filePath)) return false;

    ofstream out(m_filePath, ios::trunc);
    if (!out) return false;

    out << "# GeometryPractice users v1\n";

    vector<string> names;
    names.reserve(m_users.size());
    for (const auto& item : m_users) names.push_back(item.first);
    sort(names.begin(), names.end());

    for (const string& name : names)
    {
        const User& user = m_users.at(name);
        out << "U "
            << quoted(user.username) << ' '
            << quoted(user.passwordHash) << ' '
            << quoted(user.nickname) << ' '
            << quoted(user.createdAt) << ' '
            << quoted(user.lastLoginAt) << ' '
            << user.loginCount << ' '
            << (user.active ? 1 : 0) << '\n';
    }

    return static_cast<bool>(out);
}

void UserManager::ensureDefaultAdmin()
{
    if (m_users.find(DEFAULT_ADMIN_NAME) != m_users.end()) return;

    User admin;
    admin.username = DEFAULT_ADMIN_NAME;
    admin.passwordHash = hashPassword(DEFAULT_ADMIN_NAME, DEFAULT_ADMIN_PASSWORD);
    admin.nickname = DEFAULT_ADMIN_NICKNAME;
    admin.createdAt = util::nowString();
    admin.lastLoginAt = "";
    admin.loginCount = 0;
    admin.active = true;

    m_users[admin.username] = admin;
    m_dirty = true;
}

bool UserManager::registerUser(const string& username,
                               const string& password,
                               const string& nickname,
                               string& error)
{
    error.clear();

    const string name = normalizeUsername(username);
    if (!validateUsername(name, error)) return false;
    if (!validatePassword(password, error)) return false;

    if (m_users.find(name) != m_users.end())
    {
        error = "用户名“" + name + "”已经被注册了，请换一个。";
        return false;
    }

    string nick = util::trim(nickname);
    if (nick.empty()) nick = name;
    if (nick.size() > 60)
    {
        error = "昵称太长了，请控制在 60 个字节以内（中文约 20 个字）。";
        return false;
    }

    User user;
    user.username = name;
    user.passwordHash = hashPassword(name, password);
    user.nickname = nick;
    user.createdAt = util::nowString();
    user.lastLoginAt = "";
    user.loginCount = 0;
    user.active = true;

    m_users.emplace(name, user);
    if (!save())
    {
        m_users.erase(name);
        error = "用户文件保存失败，请检查 data 目录是否可写。";
        return false;
    }
    return true;
}

bool UserManager::login(const string& username,
                        const string& password,
                        string& error)
{
    error.clear();

    const string name = normalizeUsername(username);
    auto it = m_users.find(name);
    if (it == m_users.end())
    {
        error = "用户不存在，请先注册，或检查用户名是否输入正确。";
        return false;
    }

    if (!it->second.active)
    {
        error = "这个账号已经被管理员禁用，请联系管理员。";
        return false;
    }

    if (it->second.passwordHash != hashPassword(name, password))
    {
        error = "密码不正确，请重新输入。";
        return false;
    }

    it->second.lastLoginAt = util::nowString();
    ++it->second.loginCount;
    m_currentUsername = name;

    save();
    return true;
}

void UserManager::logout()
{
    m_currentUsername.clear();
}

bool UserManager::isLoggedIn() const
{
    return !m_currentUsername.empty() &&
           m_users.find(m_currentUsername) != m_users.end();
}

string UserManager::currentUsername() const
{
    return m_currentUsername;
}

const User& UserManager::currentUser() const
{
    static const User guest{ "", "", "游客", "", "", 0, false };
    auto it = m_users.find(m_currentUsername);
    return (it == m_users.end()) ? guest : it->second;
}

bool UserManager::isAdmin() const
{
    return m_currentUsername == DEFAULT_ADMIN_NAME;
}

bool UserManager::changePassword(const string& oldPassword,
                                 const string& newPassword,
                                 string& error)
{
    error.clear();

    if (!isLoggedIn())
    {
        error = "请先登录。";
        return false;
    }

    User& user = m_users.at(m_currentUsername);
    if (user.passwordHash != hashPassword(m_currentUsername, oldPassword))
    {
        error = "旧密码不正确。";
        return false;
    }

    if (!validatePassword(newPassword, error)) return false;
    if (oldPassword == newPassword)
    {
        error = "新密码不能和旧密码相同。";
        return false;
    }

    const string oldHash = user.passwordHash;
    user.passwordHash = hashPassword(m_currentUsername, newPassword);
    if (!save())
    {
        user.passwordHash = oldHash;
        error = "密码保存失败，请检查 data 目录是否可写。";
        return false;
    }
    return true;
}

bool UserManager::resetPassword(const string& username,
                                const string& newPassword,
                                string& error)
{
    error.clear();

    if (!isAdmin())
    {
        error = "只有管理员才能重置其他用户的密码。";
        return false;
    }

    const string name = normalizeUsername(username);
    auto it = m_users.find(name);
    if (it == m_users.end())
    {
        error = "用户不存在。";
        return false;
    }

    if (!validatePassword(newPassword, error)) return false;

    const string oldHash = it->second.passwordHash;
    it->second.passwordHash = hashPassword(name, newPassword);
    if (!save())
    {
        it->second.passwordHash = oldHash;
        error = "密码保存失败，请检查 data 目录是否可写。";
        return false;
    }
    return true;
}

bool UserManager::deleteUser(const string& username, string& error)
{
    error.clear();

    if (!isAdmin())
    {
        error = "只有管理员才能删除用户。";
        return false;
    }

    const string name = normalizeUsername(username);
    if (name == DEFAULT_ADMIN_NAME)
    {
        error = "默认管理员账号 admin 不能删除。";
        return false;
    }
    if (name == m_currentUsername)
    {
        error = "不能删除当前正在登录的账号。";
        return false;
    }

    auto it = m_users.find(name);
    if (it == m_users.end())
    {
        error = "用户不存在。";
        return false;
    }

    const User backup = it->second;
    m_users.erase(it);
    if (!save())
    {
        m_users[name] = backup;
        error = "删除失败：用户文件保存失败。";
        return false;
    }
    return true;
}

bool UserManager::setUserActive(const string& username,
                                bool active,
                                string& error)
{
    error.clear();

    if (!isAdmin())
    {
        error = "只有管理员才能启用或禁用账号。";
        return false;
    }

    const string name = normalizeUsername(username);
    if (name == DEFAULT_ADMIN_NAME && !active)
    {
        error = "默认管理员账号 admin 不能被禁用。";
        return false;
    }
    if (name == m_currentUsername && !active)
    {
        error = "不能禁用当前正在登录的账号。";
        return false;
    }

    auto it = m_users.find(name);
    if (it == m_users.end())
    {
        error = "用户不存在。";
        return false;
    }

    const bool oldValue = it->second.active;
    it->second.active = active;
    if (!save())
    {
        it->second.active = oldValue;
        error = "账号状态保存失败。";
        return false;
    }
    return true;
}

bool UserManager::getUser(const string& username, User& out) const
{
    auto it = m_users.find(normalizeUsername(username));
    if (it == m_users.end()) return false;
    out = it->second;
    return true;
}

vector<User> UserManager::listUsers() const
{
    vector<User> result;
    result.reserve(m_users.size());
    for (const auto& item : m_users) result.push_back(item.second);

    sort(result.begin(), result.end(),
        [](const User& a, const User& b) { return a.username < b.username; });
    return result;
}

bool UserManager::exists(const string& username) const
{
    return m_users.find(normalizeUsername(username)) != m_users.end();
}

int UserManager::userCount() const
{
    return static_cast<int>(m_users.size());
}

string UserManager::normalizeUsername(const string& username)
{
    return util::toLower(util::trim(username));
}

string UserManager::hashPassword(const string& username,
                                      const string& password)
{
    // 用户名、盐值、密码一起做两轮散列
    const string salted =
        "ShapeCalc|v1|" + normalizeUsername(username) + "|" + password;
    const string first = util::fnv1a64(salted);
    return first + util::fnv1a64(first + salted);
}

bool UserManager::validateUsername(const string& username, string& error)
{
    error.clear();

    if (username.empty())
    {
        error = "用户名不能为空。";
        return false;
    }
    return true;
}

bool UserManager::validatePassword(const string& password, string& error)
{
    error.clear();

    if (password.empty())
    {
        error = "密码不能为空。";
        return false;
    }
    return true;
}

const string& UserManager::getFilePath() const
{
    return m_filePath;
}
