#include "QuestionBank.h"
#include <iostream>
#include <iomanip>

using namespace std;

// 初始化
QuestionBank::QuestionBank(string name)
    : bankName(name), questionCount(0), totalScore(0), averageScore(0) {}

string QuestionBank::getName() const { return bankName; }
int QuestionBank::getCount() const { return questionCount; }
double QuestionBank::getTotalScore() const { return totalScore; }
double QuestionBank::getAverageScore() const { return averageScore; }

// 输出显示：列出所有题目
void QuestionBank::showAllQuestions() const
{
    cout << fixed << setprecision(2);
    cout << "===== " << bankName << " 全部题目（共 " << questionCount << " 道）=====" << endl;
    if (questions.empty()) {
        cout << "（题库为空）" << endl;
        return;
    }
    for (const auto& q : questions) q.display();
}

// 输出显示：统计信息
void QuestionBank::showStats() const
{
    cout << fixed << setprecision(2);
    cout << "===== " << bankName << " 统计 =====" << endl;
    cout << "题目总数：" << questionCount << endl;
    cout << "总成绩：" << totalScore << endl;
    cout << "平均分：" << averageScore << endl;
    cout << "=============================" << endl;
}

// 向题库内增加题目
bool QuestionBank::addQuestion(const TriangleItem& t)
{
    for (const auto& q : questions) {
        if (q.getId() == t.getId()) {
            cout << "编号" << t.getId() << "已存在，添加失败。" << endl;
            return false;
        }
    }
    questions.push_back(t);
    questionCount++;
    return true;
}

// 在题库内删除题目
bool QuestionBank::deleteQuestion(int id)
{
    for (auto it = questions.begin(); it != questions.end(); ++it) {
        if (it->getId() == id) {
            questions.erase(it);
            questionCount--;
            calculateStats();
            return true;
        }
    }
    return false;
}

// 查询题库的题目
TriangleItem* QuestionBank::queryQuestion(int id)
{
    for (auto& q : questions) {
        if (q.getId() == id) return &q;
    }
    return nullptr;
}

// 答题：给出一道题，输入答案，判分计分
bool QuestionBank::answerOne()
{
    if (questions.empty()) {
        cout << "题库为空，暂无题目可作答。" << endl;
        return false;
    }

    // 列出所有题目供选择
    showAllQuestions();
    int id;
    cout << "\n请输入要作答的题目编号：";
    cin >> id;

    TriangleItem* p = queryQuestion(id);
    if (!p) {
        cout << "未找到题目" << id << endl;
        return false;
    }
    if (!p->isValidTriangle()) {
        cout << "题目" << id << "不是有效三角形，无法作答。" << endl;
        return false;
    }

    // 给出题目，让用户输入答案
    cout << "\n----- 开始作答 -----" << endl;
    p->display();

    double up, ua;
    string ut;
    cout << "你的答案 - 周长："; cin >> up;
    cout << "你的答案 - 面积："; cin >> ua;
    cout << "你的答案 - 类型（如 直角三角形）："; cin >> ut;

    p->inputUserAns(up, ua, ut);

    // 判分并反馈
    cout << fixed << setprecision(2);
    cout << "正确周长：" << p->getPerimeter()
         << "   正确面积：" << p->getArea()
         << "   正确类型：" << p->getType() << endl;
    cout << "本题得分：" << p->getScore() << " / 10"
         << (p->isCorrect() ? "  —— 满分！" : "") << endl;

    calculateStats();
    return true;
}

// 计算总成绩与平均分
void QuestionBank::calculateStats()
{
    totalScore = 0;
    int answered = 0;
    for (const auto& q : questions) {
        if (q.isAnswered()) {
            totalScore += q.getScore();
            answered++;
        }
    }
    averageScore = (answered == 0) ? 0 : totalScore / answered;
}
