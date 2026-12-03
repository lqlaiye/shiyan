// 菜单和业务调用的实现

#include "App.h"
#include "ShapeQuestionBank.h"
#include "Utility.h"

#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace
{
    void printLine()
    {
        cout << "--------------------------------------------------------------------------" << endl;
    }

    void resetFormat()
    {
        cout.setf(ios::fmtflags(0), ios::floatfield);
        cout << setprecision(6);
    }

    bool readLineText(const string& prompt, string& out)
    {
        cout << prompt;
        cout.flush();
        if (!getline(cin, out)) return false;
        out = util::trim(out);
        return true;
    }

    bool readRawLine(const string& prompt, string& out)
    {
        cout << prompt;
        cout.flush();
        if (!getline(cin, out)) return false;
        if (!out.empty() && out.back() == '\r') out.pop_back();
        return true;
    }

    bool readInt(const string& prompt, int low, int high, int& out)
    {
        while (true)
        {
            string line;
            if (!readLineText(prompt, line)) return false;

            if (line.empty())
            {
                cout << "  不能为空，请输入 " << low << "~" << high << " 的整数。" << endl;
                continue;
            }

            try
            {
                size_t pos = 0;
                int value = stoi(line, &pos);
                if (pos == line.size() && value >= low && value <= high)
                {
                    out = value;
                    return true;
                }
            }
            catch (...)
            {
            }

            cout << "  输入无效，请输入 " << low << "~" << high << " 的整数。" << endl;
        }
    }
}

App::App()
    : m_users("data/users.dat"),
      m_records("data/records.dat")
{
}

int App::run()
{
    unsigned seed = static_cast<unsigned>(time(nullptr));

#if defined(_MSC_VER)
    char* seedText = nullptr;
    size_t seedLength = 0;
    if (_dupenv_s(&seedText, &seedLength, "SHAPE_SEED") == 0 && seedText != nullptr)
    {
        seed = static_cast<unsigned>(atoi(seedText));
        free(seedText);
    }
#else
    const char* seedText = getenv("SHAPE_SEED");
    if (seedText != nullptr)
    {
        seed = static_cast<unsigned>(atoi(seedText));
    }
#endif

    srand(seed);

    printLine();
    cout << "              几何图形计算练习系统" << endl;
    printLine();
    cout << "数据文件：" << m_users.getFilePath() << " 和 "
         << m_records.getFilePath() << endl;

    if (!m_users.load())
    {
        cout << "警告：用户数据加载失败，请检查 data 目录是否可写。" << endl;
    }
    if (!m_records.load())
    {
        cout << "警告：练习记录加载失败，请检查 data 目录是否可写。" << endl;
    }

    bool running = true;
    while (running)
    {
        resetFormat();

        if (!m_users.isLoggedIn())
        {
            if (!loginMenu()) running = false;
        }
        else
        {
            if (!mainMenu()) running = false;
        }
    }

    m_users.save();
    m_records.save();

    printLine();
    cout << "感谢使用，再见！" << endl;
    return 0;
}

bool App::loginMenu()
{
    while (true)
    {
        resetFormat();
        printLine();
        cout << "【登录菜单】" << endl;
        cout << "  1. 登录" << endl;
        cout << "  2. 注册新用户" << endl;
        cout << "  0. 退出系统" << endl;

        int choice = 0;
        if (!readInt("请选择：", 0, 2, choice)) return false;

        if (choice == 0) return false;

        if (choice == 2)
        {
            registerFlow();
            continue;
        }

        string username;
        string password;
        if (!readLineText("用户名：", username)) return false;
        if (!readRawLine("密码：", password)) return false;

        string error;
        if (m_users.login(username, password, error))
        {
            const User& user = m_users.currentUser();
            cout << "登录成功！欢迎 " << user.nickname
                 << "（" << user.username << "）" << endl;
            cout << "这是第 " << user.loginCount << " 次登录。" << endl;
            return true;
        }

        cout << "登录失败：" << error << endl;
    }
}

void App::registerFlow()
{
    resetFormat();
    printLine();
    cout << "【注册新用户】" << endl;
    cout << "  用户名和密码不能为空；用户名可以使用中文、空格等字符，密码也可以包含空格。" << endl;

    string username;
    string password;
    string confirm;
    string nickname;

    if (!readLineText("用户名：", username)) return;
    if (!readRawLine("密码：", password)) return;
    if (!readRawLine("确认密码：", confirm)) return;
    if (!readLineText("昵称（可以写中文，直接回车就用用户名）：", nickname)) return;

    if (password != confirm)
    {
        cout << "注册失败：两次输入的密码不一致。" << endl;
        return;
    }

    string error;
    if (m_users.registerUser(username, password, nickname, error))
    {
        cout << "注册成功！请用刚才的用户名和密码登录。" << endl;
    }
    else
    {
        cout << "注册失败：" << error << endl;
    }
}

bool App::mainMenu()
{
    while (true)
    {
        resetFormat();
        const User& user = m_users.currentUser();

        printLine();
        cout << "【主菜单】当前用户：" << user.nickname
             << "（" << user.username << "）";
        if (m_users.isAdmin()) cout << "  管理员";
        cout << endl;

        cout << "  1. 开始新练习（面积、周长）" << endl;
        cout << "  2. 回看我的做题记录（上一题 / 下一题）" << endl;
        cout << "  3. 查看我的成绩统计" << endl;
        cout << "  4. 查看排行榜（正确率 / 用时）" << endl;
        cout << "  5. 错题重做" << endl;
        if (m_users.isAdmin())
            cout << "  6. 用户管理（管理员）" << endl;
        cout << "  0. 注销登录" << endl;
        cout << "  9. 退出系统" << endl;

        int choice = 0;
        if (!readInt("请选择：", 0, 9, choice)) return false;

        switch (choice)
        {
        case 0:
            m_users.logout();
            cout << "已注销登录。" << endl;
            return true;
        case 1:
            startPractice();
            break;
        case 2:
            showRecords();
            break;
        case 3:
            showStatistics();
            break;
        case 4:
            showRankings();
            break;
        case 5:
            m_records.runRedo(m_users.currentUsername());
            break;
        case 6:
            if (m_users.isAdmin())
                userManagement();
            else
                cout << "没有这个选项，请重新选择。" << endl;
            break;
        case 9:
            return false;
        default:
            cout << "没有这个选项，请重新选择。" << endl;
            break;
        }
    }
}

void App::startPractice()
{
    resetFormat();
    printLine();
    cout << "【开始新练习】" << endl;

    int count = 0;
    if (!readInt("这次想练几道题？（1~50）：", 1, 50, count)) return;

    ShapeQuestionBank bank("本次练习");
    bank.generateQuestions(count);

    const string username = m_users.currentUsername();
    const string sessionId = m_records.newSessionId(username);
    const string startTime = util::nowString();

    cout << "本次练习共 " << count << " 道题，开始啦！" << endl;

    for (int i = 1; i <= count; ++i)
    {
        if (!bank.answerQuestion(i))
        {
            cout << "输入结束，本次练习没有做完，不保存记录。" << endl;
            return;
        }
    }

    PracticeRecord record = RecordStore::makePracticeRecord(
        username, sessionId, startTime, bank, false);

    if (!m_records.addPractice(record))
    {
        cout << "本次练习记录生成失败，没有保存。" << endl;
        return;
    }

    const bool saved = m_records.save();

    printLine();
    cout << "========== 本次练习成绩 ==========" << endl;
    cout << "  题数：" << record.questionCount << endl;
    cout << "  总得分：" << record.totalScore << " / " << record.fullScore << endl;
    cout << "  得分率：" << util::formatFixed(record.accuracy, 1) << "%" << endl;
    cout << "  全对题数：" << record.fullMarkCount()
         << " / " << record.questionCount << endl;
    cout << "  总用时：" << util::formatDuration(record.totalTime) << endl;

    if (saved)
    {
        cout << "记录已保存，可以在“回看我的做题记录”里查看。" << endl;
    }
    else
    {
        cout << "警告：记录文件保存失败，请检查 data 目录是否可写。" << endl;
    }
    printLine();
}

void App::showRecords()
{
    m_records.runReview(m_users.currentUsername());
}

void App::showStatistics()
{
    resetFormat();
    const string username = m_users.currentUsername();
    const UserStatistics stats = m_records.statistics(username);

    printLine();
    cout << "【我的成绩统计】" << username << endl;

    if (stats.questionCount == 0)
    {
        cout << "还没有做题记录，先去做一次练习吧。" << endl;
        printLine();
        return;
    }

    cout << "  正式练习次数：" << stats.sessionCount << " 次（错题重做 "
         << stats.redoSessionCount << " 次）" << endl;
    cout << "  原始作答题数：" << stats.questionCount << " 题（错题重做 "
         << stats.redoQuestionCount << " 题）" << endl;
    cout << "  总得分：" << stats.totalScore << " / " << stats.fullScore
         << "（得分率 " << util::formatFixed(stats.accuracy, 1) << "%）" << endl;
    cout << "  全对题数：" << stats.fullMarkCount << " / " << stats.questionCount
         << "（全对率 " << util::formatFixed(stats.fullMarkRate, 1) << "%）" << endl;
    cout << "  面积答对：" << stats.areaRightCount << " / " << stats.questionCount
         << " 题，周长答对：" << stats.perimeterRightCount << " / "
         << stats.questionCount << " 题" << endl;
    cout << "  总用时：" << util::formatDuration(stats.totalTime)
         << "，平均每题：" << util::formatFixed(stats.avgTime, 2) << " 秒" << endl;
    cout << "  最近练习：" << (stats.lastPractice.empty() ? "无" : stats.lastPractice) << endl;

    const auto groups = m_records.groupByShapeType(username);
    cout << "---------- 按图形分组 ----------" << endl;
    for (const auto& item : groups)
    {
        const vector<QuestionRecord>& questions = item.second;
        int fullMark = 0;
        int totalScore = 0;
        double totalTime = 0.0;

        for (const QuestionRecord& q : questions)
        {
            if (q.isFullMark()) ++fullMark;
            totalScore += q.score;
            totalTime += q.elapsed;
        }

        const int fullScore = static_cast<int>(questions.size()) * FULL_SCORE;
        const double accuracy = (fullScore > 0)
            ? 100.0 * totalScore / fullScore
            : 0.0;
        const double avgTime = questions.empty()
            ? 0.0
            : totalTime / static_cast<double>(questions.size());

        cout << "  " << item.first << "：题数 " << questions.size()
             << "，全对 " << fullMark
             << "，得分率 " << util::formatFixed(accuracy, 1) << "%"
             << "，平均用时 " << util::formatFixed(avgTime, 2) << " 秒" << endl;
    }

    const auto sessions = m_records.sortedSessions(username, SessionSort::TimeDesc);
    const int showCount = min<int>(5, static_cast<int>(sessions.size()));

    cout << "---------- 最近练习（按时间倒序，最多 5 次） ----------" << endl;
    for (int i = 0; i < showCount; ++i)
    {
        const PracticeRecord& s = sessions[static_cast<size_t>(i)];
        cout << "  " << s.startTime
             << "  题数 " << s.questionCount
             << "，得分 " << s.totalScore << "/" << s.fullScore
             << "（" << util::formatFixed(s.accuracy, 1) << "%）"
             << "，用时 " << util::formatDuration(s.totalTime)
             << (s.redoSession ? "  [错题重做]" : "") << endl;
    }

    const int totalUsers = static_cast<int>(m_records.statisticsForAll().size());
    const int accuracyRank = m_records.rankOfUserByAccuracy(username);
    const int timeRank = m_records.rankOfUserByTime(username);

    cout << "---------- 我的排名 ----------" << endl;
    cout << "  正确率排名：";
    if (accuracyRank > 0)
        cout << "第 " << accuracyRank << " 名（共 " << totalUsers << " 人）";
    else
        cout << "尚未上榜";
    cout << endl;

    cout << "  用时排名：";
    if (timeRank > 0)
        cout << "第 " << timeRank << " 名（共 " << totalUsers << " 人）";
    else
        cout << "尚未上榜";
    cout << endl;

    printLine();
}

void App::showRankings()
{
    resetFormat();
    const vector<UserStatistics> accuracyRank = m_records.rankByAccuracy();
    const vector<UserStatistics> timeRank = m_records.rankByTime();

    printLine();
    cout << "【排行榜】" << endl;

    if (accuracyRank.empty())
    {
        cout << "目前还没有人做过练习，排行榜是空的。" << endl;
        printLine();
        return;
    }

    cout << "---------- 正确率排行榜（得分率优先，平均用时次之） ----------" << endl;
    const int accuracyLimit = min<int>(10, static_cast<int>(accuracyRank.size()));
    for (int i = 0; i < accuracyLimit; ++i)
    {
        const UserStatistics& s = accuracyRank[static_cast<size_t>(i)];
        cout << "  第 " << s.rank << " 名  " << s.username
             << "  得分率 " << util::formatFixed(s.accuracy, 1) << "%"
             << "  平均用时 " << util::formatFixed(s.avgTime, 2) << " 秒"
             << "  题数 " << s.questionCount << endl;
    }

    cout << "---------- 用时排行榜（平均每题用时优先，得分率次之） ----------" << endl;
    const int timeLimit = min<int>(10, static_cast<int>(timeRank.size()));
    for (int i = 0; i < timeLimit; ++i)
    {
        const UserStatistics& s = timeRank[static_cast<size_t>(i)];
        cout << "  第 " << s.rank << " 名  " << s.username
             << "  平均用时 " << util::formatFixed(s.avgTime, 2) << " 秒"
             << "  得分率 " << util::formatFixed(s.accuracy, 1) << "%"
             << "  题数 " << s.questionCount << endl;
    }

    const string username = m_users.currentUsername();
    const int myAccuracyRank = m_records.rankOfUserByAccuracy(username);
    const int myTimeRank = m_records.rankOfUserByTime(username);

    cout << "---------- 我的名次 ----------" << endl;
    cout << "  正确率：";
    if (myAccuracyRank > 0)
        cout << "第 " << myAccuracyRank << " 名";
    else
        cout << "尚未上榜";
    cout << "；用时：";
    if (myTimeRank > 0)
        cout << "第 " << myTimeRank << " 名";
    else
        cout << "尚未上榜";
    cout << endl;

    printLine();
}

void App::userManagement()
{
    if (!m_users.isAdmin())
    {
        cout << "只有管理员才能进入用户管理。" << endl;
        return;
    }

    while (true)
    {
        resetFormat();
        printLine();
        cout << "【用户管理】共 " << m_users.userCount() << " 个用户" << endl;

        for (const User& user : m_users.listUsers())
        {
            cout << "  - " << user.username
                 << "（" << user.nickname << "）"
                 << "  状态：" << (user.active ? "正常" : "禁用")
                 << "  登录 " << user.loginCount << " 次"
                 << "  注册 " << user.createdAt
                 << "  最近登录 " << (user.lastLoginAt.empty() ? "从未" : user.lastLoginAt)
                 << endl;
        }

        cout << "  1. 删除用户" << endl;
        cout << "  2. 重置用户密码" << endl;
        cout << "  3. 启用 / 禁用账号" << endl;
        cout << "  0. 返回" << endl;

        int choice = 0;
        if (!readInt("请选择：", 0, 3, choice)) return;

        if (choice == 0) return;

        if (choice == 1)
        {
            string username;
            if (!readLineText("要删除的用户名：", username)) return;

            string confirm;
            if (!readLineText("确认删除吗？删除后该用户的练习记录也会一起删除（y/n）：", confirm)) return;
            if (util::toLower(confirm) != "y")
            {
                cout << "已取消删除。" << endl;
                continue;
            }

            string error;
            if (m_users.deleteUser(username, error))
            {
                m_records.removeUserRecords(UserManager::normalizeUsername(username));
                m_records.save();
                cout << "用户已删除，相关练习记录也已清理。" << endl;
            }
            else
            {
                cout << "删除失败：" << error << endl;
            }
        }
        else if (choice == 2)
        {
            string username;
            string newPassword;
            if (!readLineText("要重置密码的用户名：", username)) return;
            if (!readRawLine("新密码（不能为空，可以包含空格）：", newPassword)) return;

            string error;
            if (m_users.resetPassword(username, newPassword, error))
                cout << "密码重置成功。" << endl;
            else
                cout << "重置失败：" << error << endl;
        }
        else if (choice == 3)
        {
            string username;
            if (!readLineText("要启用/禁用的用户名：", username)) return;

            User target;
            if (!m_users.getUser(username, target))
            {
                cout << "用户不存在。" << endl;
                continue;
            }

            string error;
            if (m_users.setUserActive(target.username, !target.active, error))
            {
                cout << "账号 " << target.username << " 已"
                     << (target.active ? "禁用" : "启用") << "。" << endl;
            }
            else
            {
                cout << "操作失败：" << error << endl;
            }
        }
    }
}
