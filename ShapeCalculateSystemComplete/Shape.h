#pragma once
// 图形基类与六个派生类

#include <iostream>
#include <string>
#include <vector>

using namespace std;

const double PI = 3.14;
const double TOLERANCE = 1e-2;
const int FULL_SCORE = 10;

class Shape
{
protected:
    string m_name;
    double m_userArea;
    double m_userPerimeter;
    bool m_answered;
    double m_elapsedSeconds;

public:
    explicit Shape(const string& name = "图形");
    virtual ~Shape();  // 虚析构，保证 delete 基类指针安全

    virtual double area() const = 0;
    virtual double perimeter() const = 0;
    virtual string dataText() const = 0;
    virtual string formulaHint() const = 0;

    virtual string typeCode() const = 0;
    virtual vector<double> parameters() const = 0;

    string getName() const;
    void inputUserAnswer(double area, double perimeter);
    bool isAnswered() const;
    double getUserArea() const;
    double getUserPerimeter() const;
    bool isAreaRight() const;
    bool isPerimeterRight() const;
    bool isFullMark() const;
    int getScore() const;

    void setElapsedSeconds(double seconds);
    double getElapsedSeconds() const;

    bool operator>(const Shape& other) const;
    bool operator<(const Shape& other) const;
    bool operator==(const Shape& other) const;

    friend ostream& operator<<(ostream& os, const Shape& s);
};

class Square : public Shape
{
private:
    double m_side;

public:
    explicit Square(double side);

    double area() const override;
    double perimeter() const override;
    string dataText() const override;
    string formulaHint() const override;
    string typeCode() const override;
    vector<double> parameters() const override;

    double getSide() const;
};

class Rectangle : public Shape
{
private:
    double m_length;
    double m_width;

public:
    Rectangle(double length, double width);

    double area() const override;
    double perimeter() const override;
    string dataText() const override;
    string formulaHint() const override;
    string typeCode() const override;
    vector<double> parameters() const override;

    double getLength() const;
    double getWidth() const;
};

class Circle : public Shape
{
private:
    double m_radius;

public:
    explicit Circle(double radius);

    double area() const override;
    double perimeter() const override;
    string dataText() const override;
    string formulaHint() const override;
    string typeCode() const override;
    vector<double> parameters() const override;

    double getRadius() const;
};

class Triangle : public Shape
{
private:
    double m_a, m_b, m_c;

public:
    Triangle(double a, double b, double c);

    bool isValid() const;
    bool isRight() const;
    double area() const override;
    double perimeter() const override;
    string dataText() const override;
    string formulaHint() const override;
    string typeCode() const override;
    vector<double> parameters() const override;
};

class Trapezoid : public Shape
{
private:
    double m_top;
    double m_bottom;
    double m_height;

public:
    Trapezoid(double top, double bottom, double height);

    double leg() const;
    double area() const override;
    double perimeter() const override;
    string dataText() const override;
    string formulaHint() const override;
    string typeCode() const override;
    vector<double> parameters() const override;
};

class Ellipse : public Shape
{
private:
    double m_a;
    double m_b;

public:
    Ellipse(double semiMajor, double semiMinor);

    double area() const override;
    double perimeter() const override;
    string dataText() const override;
    string formulaHint() const override;
    string typeCode() const override;
    vector<double> parameters() const override;

    double getSemiMajor() const;
    double getSemiMinor() const;
};
