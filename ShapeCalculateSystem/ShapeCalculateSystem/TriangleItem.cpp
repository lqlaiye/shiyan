#include "TriangleItem.h"
#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

// 初始化
TriangleItem::TriangleItem(int id, double a, double b, double c)
    : m_id(id), m_a(a), m_b(b), m_c(c),
      m_userPeri(0), m_userArea(0), m_userType(""), m_answered(false)
{
    calculateCorrectAns();
}

//判断三边能否构成有效三角形
bool TriangleItem::isValid() const
{
    return (m_a > EPS && m_b > EPS && m_c > EPS) &&
           (m_a + m_b > m_c + EPS) &&
           (m_a + m_c > m_b + EPS) &&
           (m_b + m_c > m_a + EPS);
}

//得到三角形类型字符串
string TriangleItem::typeStr() const
{
    if (!isValid()) return "非三角形";
    bool eqAB = fabs(m_a - m_b) < EPS;
    bool eqBC = fabs(m_b - m_c) < EPS;
    bool eqAC = fabs(m_a - m_c) < EPS;
    bool isRight = fabs(m_a * m_a + m_b * m_b - m_c * m_c) < EPS ||
                   fabs(m_a * m_a + m_c * m_c - m_b * m_b) < EPS ||
                   fabs(m_b * m_b + m_c * m_c - m_a * m_a) < EPS;

    if (eqAB && eqBC)            return "等边三角形";
    if (isRight && (eqAB || eqBC || eqAC)) return "等腰直角三角形";
    if (isRight)                 return "直角三角形";
    if (eqAB || eqBC || eqAC)    return "等腰三角形";
    return "普通三角形";
}

// 修改边长，自动重算正确答案
void TriangleItem::setSides(double a, double b, double c)
{
    m_a = a;
    m_b = b;
    m_c = c;
    calculateCorrectAns();
}

// 获取
int TriangleItem::getId() const { return m_id; }

double TriangleItem::getPerimeter() const
{
    if (!isValid()) return 0;
    return m_a + m_b + m_c;
}

double TriangleItem::getArea() const
{
    if (!isValid()) return 0;
    double p = getPerimeter() / 2.0;
    return sqrt(p * (p - m_a) * (p - m_b) * (p - m_c));
}

string TriangleItem::getType() const { return typeStr(); }

bool TriangleItem::isValidTriangle() const { return isValid(); }
bool TriangleItem::isAnswered() const { return m_answered; }

// 准备正确答案（周长/面积/类型即时由 get 接口计算，此处保留接口）
void TriangleItem::calculateCorrectAns()
{
}

// 输入自己的答案
void TriangleItem::inputUserAns(double up, double ua, string ut)
{
    m_userPeri = up;
    m_userArea = ua;
    m_userType = ut;
    m_answered = true;
}

// 是否全对
bool TriangleItem::isCorrect() const
{
    if (!m_answered || !isValid()) return false;
    return fabs(m_userPeri - getPerimeter()) < 1e-2 &&
           fabs(m_userArea - getArea()) < 1e-2 &&
           m_userType == getType();
}

// 判分：周长4分，面积3分，类型3分
double TriangleItem::getScore() const
{
    if (!m_answered || !isValid()) return 0;
    double s = 0;
    if (fabs(m_userPeri - getPerimeter()) < 1e-2) s += 4;
    if (fabs(m_userArea - getArea()) < 1e-2) s += 3;
    if (m_userType == getType()) s += 3;
    return s;
}

// 输出题目信息
void TriangleItem::display() const
{
    cout << fixed << setprecision(2);
    cout << "题目" << m_id << "：三边 = " << m_a << ", " << m_b << ", " << m_c;
    if (!isValid()) {
        cout << "（非有效三角形）" << endl;
    } else {
        cout << endl;
        cout << "      请计算该三角形的周长、面积和类型" << endl;
    }
}
