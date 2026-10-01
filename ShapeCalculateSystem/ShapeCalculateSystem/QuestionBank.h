#pragma once
#include "TriangleItem.h"
#include <vector>
#include <string>

class QuestionBank
{
private:
    std::string bankName;               // 题库名称
    int questionCount;                  // 题目数量
    std::vector<TriangleItem> questions; // 包含的所有题目
    double totalScore;                  // 所做题目的总成绩
    double averageScore;                // 平均分

public:
    // 【基本操作】初始化
    QuestionBank(std::string name = "默认题库");

    // 【基本操作】获取数据
    std::string getName() const;
    int getCount() const;
    double getTotalScore() const;
    double getAverageScore() const;

    // 【基本操作】输出显示
    void showAllQuestions() const;   // 显示所有题目
    void showStats() const;           // 显示统计信息

    // 【其他操作】题库管理
    bool addQuestion(const TriangleItem& t);  // 向题库内增加题目
    bool deleteQuestion(int id);             // 在题库内删除题目
    TriangleItem* queryQuestion(int id);     // 查询题库的题目

    // 【其他操作】答题与统计
    bool answerOne();                  // 答题：给出题库中的一道题并计分
    void calculateStats();             // 计算成绩与平均分
};
