#pragma once
// 控制台菜单与流程

#include "RecordStore.h"
#include "User.h"

using namespace std;

class App
{
public:
    App();
    int run();

private:
    UserManager m_users;
    RecordStore m_records;

    bool loginMenu();
    void registerFlow();

    bool mainMenu();
    void startPractice();
    void showRecords();
    void showStatistics();
    void showRankings();
    void userManagement();
};
