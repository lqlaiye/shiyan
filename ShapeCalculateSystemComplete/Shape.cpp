// 图形类的实现

#include "Shape.h"

#include <cmath>
#include <iomanip>
#include <sstream>

using namespace std;

static string num(double v)
{
    ostringstream oss;
    if (fabs(v - floor(v + 0.5)) < 1e-9)
        oss << static_cast<long long>(floor(v + 0.5));
    else
        oss << fixed << setprecision(2) << v;
    return oss.str();
}

Shape::Shape(const string& name)
    : m_name(name), m_userArea(0), m_userPerimeter(0),
      m_answered(false), m_elapsedSeconds(0)
{}

Shape::~Shape()
{}

string Shape::getName() const { return m_name; }

void Shape::inputUserAnswer(double area, double perimeter)
{
    m_userArea = area;
    m_userPerimeter = perimeter;
    m_answered = true;
}

bool Shape::isAnswered() const { return m_answered; }
double Shape::getUserArea() const { return m_userArea; }
double Shape::getUserPerimeter() const { return m_userPerimeter; }

void Shape::setElapsedSeconds(double seconds)
{
    if (seconds < 0) seconds = 0;
    m_elapsedSeconds = seconds;
}

double Shape::getElapsedSeconds() const { return m_elapsedSeconds; }

bool Shape::isAreaRight() const
{
    return m_answered && fabs(m_userArea - area()) <= TOLERANCE;
}

bool Shape::isPerimeterRight() const
{
    return m_answered && fabs(m_userPerimeter - perimeter()) <= TOLERANCE;
}

bool Shape::isFullMark() const
{
    return isAreaRight() && isPerimeterRight();
}

int Shape::getScore() const
{
    if (!m_answered) return 0;
    int score = 0;
    // 面积 5 分，周长 5 分
    if (isAreaRight())      score += 5;
    if (isPerimeterRight()) score += 5;
    return score;
}

bool Shape::operator>(const Shape& other) const
{
    return area() > other.area() + TOLERANCE;
}

bool Shape::operator<(const Shape& other) const
{
    return area() + TOLERANCE < other.area();
}

bool Shape::operator==(const Shape& other) const
{
    return fabs(area() - other.area()) <= TOLERANCE;
}

ostream& operator<<(ostream& os, const Shape& s)
{
    ios_base::fmtflags oldFlags = os.flags();
    streamsize oldPrec = os.precision();

    os << "【" << s.getName() << "】" << s.dataText();

    os.flags(oldFlags);
    os.precision(oldPrec);
    return os;
}

Square::Square(double side)
    : Shape("正方形"), m_side(side)
{}

double Square::area() const { return m_side * m_side; }
double Square::perimeter() const { return m_side * 4; }

string Square::dataText() const
{
    return "边长 = " + num(m_side);
}

string Square::formulaHint() const
{
    return "正方形：面积 = 边长 × 边长；周长 = 边长 × 4";
}

string Square::typeCode() const { return "square"; }
vector<double> Square::parameters() const { return { m_side }; }
double Square::getSide() const { return m_side; }

Rectangle::Rectangle(double length, double width)
    : Shape("长方形"), m_length(length), m_width(width)
{}

double Rectangle::area() const { return m_length * m_width; }
double Rectangle::perimeter() const { return (m_length + m_width) * 2; }

string Rectangle::dataText() const
{
    return "长 = " + num(m_length) + "，宽 = " + num(m_width);
}

string Rectangle::formulaHint() const
{
    return "长方形：面积 = 长 × 宽；周长 = （长 + 宽）× 2";
}

string Rectangle::typeCode() const { return "rectangle"; }
vector<double> Rectangle::parameters() const { return { m_length, m_width }; }
double Rectangle::getLength() const { return m_length; }
double Rectangle::getWidth() const { return m_width; }

Circle::Circle(double radius)
    : Shape("圆形"), m_radius(radius)
{}

double Circle::area() const { return m_radius * m_radius * PI; }
double Circle::perimeter() const { return 2 * m_radius * PI; }

string Circle::dataText() const
{
    return "半径 = " + num(m_radius) + "（圆周率取 3.14）";
}

string Circle::formulaHint() const
{
    return "圆：面积 = 半径 × 半径 × 3.14；周长 = 半径 × 2 × 3.14";
}

string Circle::typeCode() const { return "circle"; }
vector<double> Circle::parameters() const { return { m_radius }; }
double Circle::getRadius() const { return m_radius; }

Triangle::Triangle(double a, double b, double c)
    : Shape("三角形"), m_a(a), m_b(b), m_c(c)
{}

bool Triangle::isValid() const
{
    return m_a > 0 && m_b > 0 && m_c > 0 &&
        m_a + m_b > m_c && m_a + m_c > m_b && m_b + m_c > m_a;
}

bool Triangle::isRight() const
{
    if (!isValid()) return false;

    const double eps = 1e-6;
    double a2 = m_a * m_a, b2 = m_b * m_b, c2 = m_c * m_c;
    return fabs(a2 + b2 - c2) < eps ||
           fabs(a2 + c2 - b2) < eps ||
           fabs(b2 + c2 - a2) < eps;
}

double Triangle::area() const
{
    if (!isValid()) return 0;
    double p = (m_a + m_b + m_c) / 2.0;
    return sqrt(p * (p - m_a) * (p - m_b) * (p - m_c));
}

double Triangle::perimeter() const { return m_a + m_b + m_c; }

string Triangle::dataText() const
{
    string text = "三条边 = " + num(m_a) + "，" + num(m_b) + "，" + num(m_c);
    if (isRight()) text += "（这三条边能组成直角三角形）";
    return text;
}

string Triangle::formulaHint() const
{
    return "三角形：面积 = 底 × 高 ÷ 2（也可用海伦公式）；"
        "周长 = 三条边相加。直角三角形还可以用两条直角边相乘 ÷ 2 求面积";
}

string Triangle::typeCode() const { return "triangle"; }
vector<double> Triangle::parameters() const { return { m_a, m_b, m_c }; }

Trapezoid::Trapezoid(double top, double bottom, double height)
    : Shape("等腰梯形"), m_top(top), m_bottom(bottom), m_height(height)
{}

double Trapezoid::leg() const
{
    double half = (m_bottom - m_top) / 2.0;
    return sqrt(half * half + m_height * m_height);
}

double Trapezoid::area() const
{
    return (m_top + m_bottom) * m_height / 2.0;
}

double Trapezoid::perimeter() const
{
    return m_top + m_bottom + 2 * leg();
}

string Trapezoid::dataText() const
{
    return "上底 = " + num(m_top) + "，下底 = " + num(m_bottom) +
        "，高 = " + num(m_height) + "（等腰梯形）";
}

string Trapezoid::formulaHint() const
{
    return "等腰梯形：面积 = （上底 + 下底）× 高 ÷ 2；"
        "周长 = 上底 + 下底 + 两条腰，腰 = √(半差² + 高²)";
}

string Trapezoid::typeCode() const { return "trapezoid"; }
vector<double> Trapezoid::parameters() const { return { m_top, m_bottom, m_height }; }

Ellipse::Ellipse(double semiMajor, double semiMinor)
    : Shape("椭圆"), m_a(semiMajor), m_b(semiMinor)
{}

double Ellipse::area() const
{
    return PI * m_a * m_b;
}

double Ellipse::perimeter() const
{
    return PI * (3 * (m_a + m_b) - sqrt((3 * m_a + m_b) * (m_a + 3 * m_b)));
}

string Ellipse::dataText() const
{
    return "长半轴 a = " + num(m_a) + "，短半轴 b = " + num(m_b);
}

string Ellipse::formulaHint() const
{
    return "椭圆：面积 = 3.14 × 长半轴 × 短半轴；"
        "周长 ≈ 3.14 × [3(a+b) - √((3a+b)(a+3b))]";
}

string Ellipse::typeCode() const { return "ellipse"; }
vector<double> Ellipse::parameters() const { return { m_a, m_b }; }
double Ellipse::getSemiMajor() const { return m_a; }
double Ellipse::getSemiMinor() const { return m_b; }
