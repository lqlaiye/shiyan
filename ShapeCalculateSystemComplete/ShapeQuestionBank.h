#pragma once
// 题库类

#include "Shape.h"

#include <string>
#include <vector>

using namespace std;

class ShapeQuestionBank
{
private:
    string m_bankName;
    vector<Shape*> m_questions;
    int m_answeredCount;
    double m_totalScore;
    double m_averageScore;
    int m_fullMarkCount;

public:
    explicit ShapeQuestionBank(const string& name = "几何图形题库");
    ~ShapeQuestionBank();

    ShapeQuestionBank(const ShapeQuestionBank&) = delete;
    ShapeQuestionBank& operator=(const ShapeQuestionBank&) = delete;

    static Shape* createRandomShape();

    static Shape* createShapeByType(const string& typeCode,
                                    const vector<double>& params);

    void generateQuestions(int count);
    bool answerQuestion(int no);
    bool answerAllQuestions();

    void showAllQuestions() const;
    void showReview() const;
    Shape* showQuestionDetail(int no) const;
    void showStats();

    void addQuestion(Shape* s);
    bool removeQuestion(int no);
    void clear();

    string getName() const;
    int getCount() const;
    int getAnsweredCount() const;
    double getTotalScore() const;
    double getAverageScore() const;

    Shape* operator[](int index) const;
    ShapeQuestionBank& operator+=(Shape* s);

    void calculateStats();
};
