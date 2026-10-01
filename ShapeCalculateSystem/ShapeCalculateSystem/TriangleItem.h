#pragma once
#include <string>

const double EPS = 1e-6;

class TriangleItem
{
private:
    double m_a, m_b, m_c;       // 几何数据成员：三条边长
    int m_id;                   // 题目数据成员：题目编号
    double m_userPeri;          // 用户答案：周长
    double m_userArea;          // 用户答案：面积
    std::string m_userType;     // 用户答案：三角形类型
    bool m_answered;            // 是否已作答

    bool isValid() const;               // 辅助：判断是否为有效三角形
    std::string typeStr() const;        // 辅助：得到三角形类型字符串

public:
    // 初始化
    TriangleItem(int id = 0, double a = 0, double b = 0, double c = 0);

    // 修改、获取
    void setSides(double a, double b, double c);   // 修改边长（用户输入）
    int getId() const;
    double getPerimeter() const;
    double getArea() const;
    std::string getType() const;
    bool isValidTriangle() const;                  // 对外暴露有效性
    bool isAnswered() const;

    
    void calculateCorrectAns();                             // 计算（准备）正确答案
    void inputUserAns(double up, double ua, std::string ut); // 输入自己的答案
    bool isCorrect() const;                                 // 判断是否全对
    double getScore() const;                                // 判分（满分10）
    void display() const;                                   // 输出题目信息
};
