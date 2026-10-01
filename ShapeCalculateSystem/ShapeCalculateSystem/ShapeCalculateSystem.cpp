#include <iostream>
#include <cstdlib>
#include <string>
#include "TriangleItem.h"
#include "QuestionBank.h"

using namespace std;

int main()
{
    system("chcp 65001 >nul"); // 切换控制台为UTF-8，使中文正常显示

    QuestionBank bank("三角形题库");
    int choice;

    while (true)
    {
        cout << "\n========== 三角形题库系统 ==========" << endl;
        cout << "1. 添加题目（输入三边长，自动判断有效性）" << endl;
        cout << "2. 答题（选择一道题作答并自动判分）" << endl;
        cout << "3. 查询题目" << endl;
        cout << "4. 删除题目" << endl;
        cout << "5. 查看统计" << endl;
        cout << "0. 退出" << endl;
        cout << "请选择操作：";
        cin >> choice;

        if (choice == 1)
        {
            // 手动输入三角形数据，判断是否有效，有效才加入题库
            int id;
            double a, b, c;
            cout << "请输入题目编号：";
            cin >> id;
            cout << "请输入三边长 a b c（用空格隔开）：";
            cin >> a >> b >> c;

            TriangleItem t(id, a, b, c);
            if (!t.isValidTriangle()) {
                cout << "这三边不能构成有效三角形，未加入题库。" << endl;
            } else if (bank.addQuestion(t)) {
                cout << "题目已加入题库。" << endl;
            }
        }
        else if (choice == 2)
        {
            bank.answerOne();
        }
        else if (choice == 3)
        {
            int id;
            cout << "请输入要查询的题目编号：";
            cin >> id;
            TriangleItem* p = bank.queryQuestion(id);
            if (p) p->display();
            else cout << "未找到题目" << id << endl;
        }
        else if (choice == 4)
        {
            int id;
            cout << "请输入要删除的题目编号：";
            cin >> id;
            if (bank.deleteQuestion(id)) cout << "删除成功。" << endl;
            else cout << "未找到题目，删除失败。" << endl;
        }
        else if (choice == 5)
        {
            bank.calculateStats();
            bank.showStats();
        }
        else if (choice == 0)
        {
            cout << "程序已退出。" << endl;
            break;
        }
        else
        {
            cout << "无效输入，请重新选择。" << endl;
        }
    }

    return 0;
}
