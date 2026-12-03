#pragma once
// 练习记录、统计和排行

#include "Shape.h"

#include <map>
#include <string>
#include <vector>

using namespace std;

class ShapeQuestionBank;

struct QuestionRecord
{
    string sessionId;
    string username;
    string time;
    string typeCode;
    string shapeName;
    int questionIndex = 0;
    vector<double> params;

    double correctArea = 0;
    double correctPerimeter = 0;
    double userArea = 0;
    double userPerimeter = 0;

    bool areaRight = false;
    bool perimeterRight = false;
    int score = 0;
    double elapsed = 0;

    bool redo = false;
    bool redone = false;

    bool isFullMark() const { return areaRight && perimeterRight; }
};

struct PracticeRecord
{
    string sessionId;
    string username;
    string startTime;
    int questionCount = 0;
    int totalScore = 0;
    int fullScore = 0;
    double accuracy = 0;
    double totalTime = 0;
    bool redoSession = false;

    vector<QuestionRecord> questions;

    int fullMarkCount() const
    {
        int count = 0;
        for (const QuestionRecord& q : questions)
        {
            if (q.isFullMark()) ++count;
        }
        return count;
    }
};

struct UserStatistics
{
    string username;

    int sessionCount = 0;
    int questionCount = 0;
    int redoSessionCount = 0;
    int redoQuestionCount = 0;
    int fullMarkCount = 0;
    int areaRightCount = 0;
    int perimeterRightCount = 0;

    int totalScore = 0;
    int fullScore = 0;
    double accuracy = 0;
    double fullMarkRate = 0;
    double totalTime = 0;
    double avgTime = 0;

    string lastPractice;
    int rank = 0;
};

enum class QuestionSort
{
    TimeAsc,
    ScoreDesc,
    ElapsedAsc,
    TypeAsc
};

enum class SessionSort
{
    TimeDesc,
    TimeAsc,
    ScoreDesc,
    AccuracyDesc
};

class RecordStore
{
public:
    explicit RecordStore(const string& filePath = "data/records.dat");

    bool load();
    bool save() const;

    string newSessionId(const string& username) const;
    bool addPractice(const PracticeRecord& record);
    bool removeUserRecords(const string& username);

    vector<PracticeRecord> getSessions(const string& username) const;
    bool getSession(const string& sessionId, PracticeRecord& out) const;
    vector<QuestionRecord> getAllQuestions(const string& username) const;
    vector<QuestionRecord> getWrongQuestions(const string& username,
                                             bool includeRedone = false) const;

    UserStatistics statistics(const string& username) const;
    vector<UserStatistics> statisticsForAll() const;

    map<string, vector<PracticeRecord>> groupByUser() const;
    map<string, vector<QuestionRecord>> groupByShapeType(const string& username) const;
    map<string, vector<PracticeRecord>> groupByDate(const string& username) const;

    vector<QuestionRecord> sortedQuestions(const string& username,
                                           QuestionSort mode) const;
    vector<PracticeRecord> sortedSessions(const string& username,
                                          SessionSort mode) const;

    vector<UserStatistics> rankByAccuracy() const;
    vector<UserStatistics> rankByTime() const;

    int rankOfUserByAccuracy(const string& username) const;
    int rankOfUserByTime(const string& username) const;

    bool markRedone(const string& sessionId, int questionIndex, bool correct);

    static QuestionRecord makeQuestionRecord(const Shape& shape,
                                             const string& sessionId,
                                             const string& username,
                                             bool redo);

    static PracticeRecord makePracticeRecord(const string& username,
                                             const string& sessionId,
                                             const string& startTime,
                                             const ShapeQuestionBank& bank,
                                             bool redoSession);

    void runReview(const string& username) const;
    void runRedo(const string& username);

    int sessionCount() const;
    int questionCount() const;
    const string& getFilePath() const;

private:
    string m_filePath;
    vector<PracticeRecord> m_records;

    void recalculate(PracticeRecord& record) const;
    bool reviewSession(const string& username,
                       const string& sessionId) const;
    void redoSelected(const string& username,
                      const vector<QuestionRecord>& selected);
};
