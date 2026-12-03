// 题库类的实现

#include "ShapeQuestionBank.h"

#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

namespace {
    void printLine()
    {
        cout << "--------------------------------------------------------------------------" << endl;
    }

    void printQuestionBody(Shape* p)
    {
        cout << *p << endl;
        cout << "   公式提示：" << p->formulaHint() << endl;
    }

    bool readDouble(const string& prompt, double& value)
    {
        while (true)
        {
            cout << prompt;
            cout.flush();

            string text;
            if (!getline(cin, text)) return false;

            size_t begin = 0;
            size_t end = text.size();
            while (begin < end && isspace(static_cast<unsigned char>(text[begin]))) ++begin;
            while (end > begin && isspace(static_cast<unsigned char>(text[end - 1]))) --end;
            text = text.substr(begin, end - begin);

            if (text.empty())
            {
                cout << "  这一项不能为空，请重新输入。" << endl;
                continue;
            }

            try
            {
                size_t pos = 0;
                double parsed = stod(text, &pos);
                if (pos == text.size() && isfinite(parsed))
                {
                    value = parsed;
                    return true;
                }
            }
            catch (...)
            {
            }

            cout << "  这一项要输入数字哦（可以是小数），请重新输入一次。" << endl;
        }
    }

    int randInt(int lo, int hi)
    {
        return lo + rand() % (hi - lo + 1);
    }
}

ShapeQuestionBank::ShapeQuestionBank(const string& name)
    : m_bankName(name), m_answeredCount(0), m_totalScore(0),
      m_averageScore(0), m_fullMarkCount(0)
{}

ShapeQuestionBank::~ShapeQuestionBank()
{
    clear();
}

void ShapeQuestionBank::generateQuestions(int count)
{
    clear();

    for (int i = 0; i < count; ++i)
    {
        m_questions.push_back(ShapeQuestionBank::createRandomShape());
    }
    calculateStats();
}

void ShapeQuestionBank::addQuestion(Shape* s)
{
    if (s != nullptr)
    {
        m_questions.push_back(s);
        calculateStats();
    }
}

ShapeQuestionBank& ShapeQuestionBank::operator+=(Shape* s)
{
    addQuestion(s);
    return *this;
}

bool ShapeQuestionBank::answerQuestion(int no)
{
    if (no < 1 || no > getCount())
    {
        cout << "没有第 " << no << " 道题哦，本次练习一共 " << getCount() << " 道题。" << endl;
        return false;
    }

    Shape* p = m_questions[no - 1];

    printLine();
    cout << "第 " << no << " 题（共 " << getCount() << " 题）" << endl;
    printQuestionBody(p);
    cout << "请你分别算出它的【面积】和【周长】，算完填在下面。" << endl;

    // 只统计答题输入时间
    auto start = chrono::steady_clock::now();

    double userArea = 0, userPerimeter = 0;
    if (!readDouble("  面积 = ", userArea)) return false;
    if (!readDouble("  周长 = ", userPerimeter)) return false;

    auto end = chrono::steady_clock::now();
    double elapsed = chrono::duration<double>(end - start).count();

    p->inputUserAnswer(userArea, userPerimeter);
    p->setElapsedSeconds(elapsed);

    cout << fixed << setprecision(2);
    cout << "  正确答案：面积 = " << p->area()
        << "，周长 = " << p->perimeter() << endl;

    if (p->isFullMark())
    {
        cout << "  太棒了！面积和周长都算对了，本题得 " << p->getScore() << " 分。" << endl;
    }
    else
    {
        if (p->isAreaRight())
            cout << "  面积算对了（+5 分）。" << endl;
        else
            cout << "  面积还不对哦，正确面积是 " << p->area() << "。" << endl;

        if (p->isPerimeterRight())
            cout << "  周长算对了（+5 分）。" << endl;
        else
            cout << "  周长还不对哦，正确周长是 " << p->perimeter() << "。" << endl;

        cout << "  本题得 " << p->getScore() << " 分，再想一想公式吧！" << endl;
    }

    cout << "  本题用时：" << elapsed << " 秒" << endl;

    calculateStats();
    return true;
}

bool ShapeQuestionBank::answerAllQuestions()
{
    if (getCount() == 0)
    {
        cout << "题库里还没有题目，请先让我出题。" << endl;
        return false;
    }

    for (int i = 1; i <= getCount(); ++i)
    {
        if (!answerQuestion(i))
        {
            cout << "\n输入提前结束，本轮练习没有全部完成，本次记录不会保存。" << endl;
            return false;
        }
    }

    printLine();
    cout << "这一轮练习做完了，来看看你的成绩吧！" << endl;
    showStats();
    return true;
}

void ShapeQuestionBank::showAllQuestions() const
{
    printLine();
    cout << "题库：" << m_bankName << "（共 " << getCount() << " 道题）" << endl;

    if (m_questions.empty())
    {
        cout << "（题库还是空的，请先开始一次新练习）" << endl;
        printLine();
        return;
    }

    for (int i = 0; i < getCount(); ++i)
    {
        cout << "  " << (i + 1) << ". " << *m_questions[i] << endl;
    }
    printLine();
}

Shape* ShapeQuestionBank::showQuestionDetail(int no) const
{
    if (no < 1 || no > getCount())
    {
        cout << "没有第 " << no << " 道题哦。" << endl;
        return nullptr;
    }

    Shape* p = m_questions[no - 1];

    printLine();
    cout << "第 " << no << " 题" << endl;
    printQuestionBody(p);

    cout << fixed << setprecision(2);
    cout << "  正确答案：面积 = " << p->area() << "，周长 = " << p->perimeter() << endl;

    if (p->isAnswered())
    {
        cout << "  你的答案：面积 = " << p->getUserArea()
            << "，周长 = " << p->getUserPerimeter() << endl;
        cout << "  本题得分：" << p->getScore() << " / " << FULL_SCORE << endl;
    }
    else
    {
        cout << "  （这道题你还没有作答）" << endl;
    }
    printLine();

    return p;
}

void ShapeQuestionBank::showReview() const
{
    int answered = 0;
    for (int i = 0; i < getCount(); ++i)
        if (m_questions[i]->isAnswered()) answered++;

    printLine();
    cout << "回看：我已经做了 " << answered << " 道题（题库共 " << getCount() << " 道）" << endl;

    if (answered == 0)
    {
        cout << "（还没有做过题目，先选 1 开始练习吧）" << endl;
        printLine();
        return;
    }

    cout << fixed << setprecision(2);
    for (int i = 0; i < getCount(); ++i)
    {
        Shape* p = m_questions[i];
        if (!p->isAnswered()) continue;

        cout << "  第 " << (i + 1) << " 题：" << *p << endl;
        cout << "      我的答案：面积 = " << p->getUserArea()
            << "，周长 = " << p->getUserPerimeter() << endl;
        cout << "      正确答案：面积 = " << p->area()
            << "，周长 = " << p->perimeter() << endl;
        cout << "      面积 " << (p->isAreaRight() ? "√" : "×")
            << "   周长 " << (p->isPerimeterRight() ? "√" : "×")
            << "   得分 " << p->getScore() << " / " << FULL_SCORE;

        if (i + 1 < getCount() && m_questions[i + 1]->isAnswered())
        {
            Shape* q = m_questions[i + 1];
            if (*p > *q)
                cout << "   （这道题的图形比下一道题大）";
            else if (*p < *q)
                cout << "   （这道题的图形比下一道题小）";
        }
        cout << endl;
    }
    printLine();
}

void ShapeQuestionBank::calculateStats()
{
    m_totalScore = 0;
    m_answeredCount = 0;
    m_fullMarkCount = 0;

    for (Shape* p : m_questions)
    {
        if (p->isAnswered())
        {
            m_totalScore += p->getScore();
            m_answeredCount++;
            if (p->isFullMark()) m_fullMarkCount++;
        }
    }

    m_averageScore = (m_answeredCount == 0) ? 0.0 : m_totalScore / m_answeredCount;
}

void ShapeQuestionBank::showStats()
{
    calculateStats();

    printLine();
    cout << "========== " << m_bankName << " 成绩汇总 ==========" << endl;
    cout << "  题库题目总数：" << getCount() << " 道" << endl;
    cout << "  已经作答题数：" << m_answeredCount << " 道" << endl;
    cout << fixed << setprecision(2);
    cout << "  总成绩：" << m_totalScore << " 分（满分 "
        << m_answeredCount * FULL_SCORE << " 分）" << endl;
    cout << "  平均分：" << m_averageScore << " 分 / 题" << endl;
    cout << "  满分题数：" << m_fullMarkCount << " 道" << endl;

    if (m_answeredCount > 0)
    {
        double rate = 100.0 * m_fullMarkCount / m_answeredCount;
        cout << "  一次全对的比例：" << rate << "%" << endl;

        if (rate >= 90.0)      cout << "  评价：非常棒，你把公式记得很牢！" << endl;
        else if (rate >= 70.0) cout << "  评价：不错哦，再仔细一点就更好啦！" << endl;
        else if (rate >= 50.0) cout << "  评价：及格啦，把做错的题再看一遍吧。" << endl;
        else                   cout << "  评价：别着急，先复习公式，然后再练一遍。" << endl;
    }
    printLine();
}

bool ShapeQuestionBank::removeQuestion(int no)
{
    if (no < 1 || no > getCount())
    {
        cout << "没有第 " << no << " 道题哦，删除失败。" << endl;
        return false;
    }

    delete m_questions[no - 1];
    m_questions.erase(m_questions.begin() + (no - 1));

    calculateStats();
    cout << "第 " << no << " 道题已经删除。" << endl;
    return true;
}

void ShapeQuestionBank::clear()
{
    for (Shape* p : m_questions)
    {
        delete p;
        p = nullptr;
    }
    m_questions.clear();
    calculateStats();
}

string ShapeQuestionBank::getName() const { return m_bankName; }
int ShapeQuestionBank::getCount() const { return static_cast<int>(m_questions.size()); }
int ShapeQuestionBank::getAnsweredCount() const { return m_answeredCount; }
double ShapeQuestionBank::getTotalScore() const { return m_totalScore; }
double ShapeQuestionBank::getAverageScore() const { return m_averageScore; }

Shape* ShapeQuestionBank::operator[](int index) const
{
    if (index < 0 || index >= getCount()) return nullptr;
    return m_questions[index];
}

Shape* ShapeQuestionBank::createRandomShape()
{
    int type = randInt(1, 6);

    // 随机生成一种图形
    switch (type)
    {
    case 1:
        return new Square(randInt(2, 20));

    case 2:
        return new Rectangle(randInt(2, 20), randInt(2, 20));

    case 3:
        return new Circle(randInt(1, 10));

    case 4:
    {
        static const int triples[6][3] = {
            {3, 4, 5}, {6, 8, 10}, {5, 12, 13},
            {9, 12, 15}, {8, 15, 17}, {12, 16, 20}
        };
        int k = randInt(0, 5);
        int a = triples[k][0], b = triples[k][1], c = triples[k][2];
        if (randInt(0, 1) == 1) { int t = a; a = b; b = t; }
        return new Triangle(a, b, c);
    }

    case 5:
    {
        static const int pyth[5][2] = { {3, 4}, {4, 3}, {6, 8}, {8, 6}, {5, 12} };
        int k = randInt(0, 4);
        int half = pyth[k][0];
        int h = pyth[k][1];
        int top = randInt(1, 10);
        return new Trapezoid(top, top + 2 * half, h);
    }

    default:
    {
        int a = randInt(2, 10);
        int b = randInt(1, a - 1);
        return new Ellipse(a, b);
    }
    }
}

Shape* ShapeQuestionBank::createShapeByType(const string& typeCode,
                                            const vector<double>& params)
{
    auto positive = [](double v) { return v > 0 && v < 1e9; };

    if (typeCode == "square" && params.size() >= 1 && positive(params[0]))
        return new Square(params[0]);

    if (typeCode == "rectangle" && params.size() >= 2 &&
        positive(params[0]) && positive(params[1]))
        return new Rectangle(params[0], params[1]);

    if (typeCode == "circle" && params.size() >= 1 && positive(params[0]))
        return new Circle(params[0]);

    if (typeCode == "triangle" && params.size() >= 3)
    {
        Triangle* t = new Triangle(params[0], params[1], params[2]);
        if (t->isValid()) return t;
        delete t;
        return nullptr;
    }

    if (typeCode == "trapezoid" && params.size() >= 3 &&
        positive(params[0]) && positive(params[1]) && positive(params[2]))
        return new Trapezoid(params[0], params[1], params[2]);

    if (typeCode == "ellipse" && params.size() >= 2 &&
        positive(params[0]) && positive(params[1]))
        return new Ellipse(params[0], params[1]);

    return nullptr;
}
