// 练习记录仓库的实现

#include "RecordStore.h"
#include "ShapeQuestionBank.h"
#include "Utility.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <unordered_map>

using namespace std;

namespace
{
    void printLine()
    {
        cout << "--------------------------------------------------------------------------" << endl;
    }

    bool readLineText(const string& prompt, string& out)
    {
        cout << prompt;
        cout.flush();
        if (!getline(cin, out)) return false;
        out = util::trim(out);
        return true;
    }

    bool readInt(const string& prompt, int low, int high, int& out)
    {
        while (true)
        {
            string line;
            if (!readLineText(prompt, line)) return false;

            if (line.empty())
            {
                cout << "  不能为空，请输入 " << low << "~" << high << " 的整数。" << endl;
                continue;
            }

            try
            {
                size_t pos = 0;
                int value = stoi(line, &pos);
                if (pos == line.size() && value >= low && value <= high)
                {
                    out = value;
                    return true;
                }
            }
            catch (...)
            {
            }

            cout << "  输入无效，请输入 " << low << "~" << high << " 的整数。" << endl;
        }
    }

    unique_ptr<Shape> rebuildShape(const QuestionRecord& q)
    {
        return unique_ptr<Shape>(
            ShapeQuestionBank::createShapeByType(q.typeCode, q.params));
    }

    void recalculateRecord(PracticeRecord& record)
    {
        int totalScore = 0;
        int fullScore = 0;
        double totalTime = 0;

        for (const QuestionRecord& q : record.questions)
        {
            totalScore += q.score;
            fullScore += FULL_SCORE;
            totalTime += q.elapsed;
        }

        record.questionCount = static_cast<int>(record.questions.size());
        record.totalScore = totalScore;
        record.fullScore = fullScore;
        record.totalTime = totalTime;
        record.accuracy = (fullScore > 0)
            ? 100.0 * totalScore / fullScore
            : 0.0;
    }
}

RecordStore::RecordStore(const string& filePath)
    : m_filePath(filePath)
{
}

bool RecordStore::load()
{
    m_records.clear();

    ifstream in(m_filePath);
    if (!in) return true;

    unordered_map<string, size_t> sessionIndex;
    string line;

    while (getline(in, line))
    {
        if (line.empty() || line.front() == '#') continue;

        istringstream iss(line);
        char tag = 0;
        if (!(iss >> tag)) continue;

        if (tag == 'S')
        {
            PracticeRecord record;
            int redo = 0;
            if (!(iss >> quoted(record.sessionId)
                      >> quoted(record.username)
                      >> quoted(record.startTime)
                      >> record.questionCount
                      >> record.totalScore
                      >> record.fullScore
                      >> record.accuracy
                      >> record.totalTime
                      >> redo))
            {
                continue;
            }

            record.redoSession = (redo != 0);
            sessionIndex[record.sessionId] = m_records.size();
            m_records.push_back(move(record));
        }
        else if (tag == 'Q')
        {
            QuestionRecord q;
            int paramCount = 0;
            int areaRight = 0;
            int perimeterRight = 0;
            int redo = 0;
            int redone = 0;

            if (!(iss >> quoted(q.sessionId)
                      >> quoted(q.username)
                      >> quoted(q.time)
                      >> quoted(q.typeCode)
                      >> quoted(q.shapeName)
                      >> q.questionIndex
                      >> paramCount))
            {
                continue;
            }

            if (paramCount < 0 || paramCount > 16) continue;

            q.params.resize(static_cast<size_t>(paramCount));
            bool paramsOk = true;
            for (int i = 0; i < paramCount; ++i)
            {
                if (!(iss >> q.params[static_cast<size_t>(i)]))
                {
                    paramsOk = false;
                    break;
                }
            }
            if (!paramsOk) continue;

            if (!(iss >> q.correctArea
                      >> q.correctPerimeter
                      >> q.userArea
                      >> q.userPerimeter
                      >> areaRight
                      >> perimeterRight
                      >> q.score
                      >> q.elapsed
                      >> redo
                      >> redone))
            {
                continue;
            }

            q.areaRight = (areaRight != 0);
            q.perimeterRight = (perimeterRight != 0);
            q.redo = (redo != 0);
            q.redone = (redone != 0);

            auto it = sessionIndex.find(q.sessionId);
            if (it == sessionIndex.end()) continue;

            PracticeRecord& record = m_records[it->second];
            if (q.questionIndex < 0)
            {
                q.questionIndex = static_cast<int>(record.questions.size());
            }
            record.questions.push_back(move(q));
        }
    }

    m_records.erase(
        remove_if(m_records.begin(), m_records.end(),
            [](const PracticeRecord& r) { return r.questions.empty(); }),
        m_records.end());

    for (PracticeRecord& record : m_records)
    {
        recalculateRecord(record);
    }

    return true;
}

bool RecordStore::save() const
{
    if (!util::ensureParentDirectory(m_filePath)) return false;

    ofstream out(m_filePath, ios::trunc);
    if (!out) return false;

    out << "# GeometryPractice records v1\n";
    out << fixed << setprecision(6);

    for (const PracticeRecord& record : m_records)
    {
        out << "S "
            << quoted(record.sessionId) << ' '
            << quoted(record.username) << ' '
            << quoted(record.startTime) << ' '
            << record.questionCount << ' '
            << record.totalScore << ' '
            << record.fullScore << ' '
            << record.accuracy << ' '
            << record.totalTime << ' '
            << (record.redoSession ? 1 : 0) << '\n';

        for (const QuestionRecord& q : record.questions)
        {
            out << "Q "
                << quoted(q.sessionId) << ' '
                << quoted(q.username) << ' '
                << quoted(q.time) << ' '
                << quoted(q.typeCode) << ' '
                << quoted(q.shapeName) << ' '
                << q.questionIndex << ' '
                << q.params.size();

            for (double param : q.params)
            {
                out << ' ' << param;
            }

            out << ' ' << q.correctArea
                << ' ' << q.correctPerimeter
                << ' ' << q.userArea
                << ' ' << q.userPerimeter
                << ' ' << (q.areaRight ? 1 : 0)
                << ' ' << (q.perimeterRight ? 1 : 0)
                << ' ' << q.score
                << ' ' << q.elapsed
                << ' ' << (q.redo ? 1 : 0)
                << ' ' << (q.redone ? 1 : 0) << '\n';
        }
    }

    return static_cast<bool>(out);
}

string RecordStore::newSessionId(const string& username) const
{
    const string base = username + "_" + util::compactTime(util::nowString());

    int suffix = 0;
    while (true)
    {
        const string candidate = base + "_" + to_string(++suffix);
        bool exists = false;
        for (const PracticeRecord& record : m_records)
        {
            if (record.sessionId == candidate)
            {
                exists = true;
                break;
            }
        }
        if (!exists) return candidate;
    }
}

bool RecordStore::addPractice(const PracticeRecord& record)
{
    if (record.questions.empty()) return false;

    PracticeRecord copy = record;
    recalculateRecord(copy);
    m_records.push_back(move(copy));
    return true;
}

bool RecordStore::removeUserRecords(const string& username)
{
    const size_t before = m_records.size();
    m_records.erase(
        remove_if(m_records.begin(), m_records.end(),
            [&username](const PracticeRecord& r) { return r.username == username; }),
        m_records.end());
    return m_records.size() != before;
}

vector<PracticeRecord> RecordStore::getSessions(const string& username) const
{
    vector<PracticeRecord> result;
    for (const PracticeRecord& record : m_records)
    {
        if (record.username == username) result.push_back(record);
    }

    sort(result.begin(), result.end(),
        [](const PracticeRecord& a, const PracticeRecord& b)
        {
            if (a.startTime != b.startTime) return a.startTime > b.startTime;
            return a.sessionId > b.sessionId;
        });
    return result;
}

bool RecordStore::getSession(const string& sessionId, PracticeRecord& out) const
{
    for (const PracticeRecord& record : m_records)
    {
        if (record.sessionId == sessionId)
        {
            out = record;
            return true;
        }
    }
    return false;
}

vector<QuestionRecord> RecordStore::getAllQuestions(const string& username) const
{
    vector<QuestionRecord> result;
    for (const PracticeRecord& record : m_records)
    {
        if (record.username != username) continue;
        for (const QuestionRecord& q : record.questions)
        {
            result.push_back(q);
        }
    }
    return result;
}

vector<QuestionRecord> RecordStore::getWrongQuestions(const string& username,
                                                      bool includeRedone) const
{
    vector<QuestionRecord> result;

    for (const PracticeRecord& record : m_records)
    {
        if (record.username != username) continue;

        for (const QuestionRecord& q : record.questions)
        {
            // 重做记录和已掌握的题不再进错题本
            if (q.redo) continue;
            if (q.isFullMark()) continue;
            if (!includeRedone && q.redone) continue;
            result.push_back(q);
        }
    }

    sort(result.begin(), result.end(),
        [](const QuestionRecord& a, const QuestionRecord& b)
        {
            if (a.time != b.time) return a.time > b.time;
            if (a.sessionId != b.sessionId) return a.sessionId > b.sessionId;
            return a.questionIndex > b.questionIndex;
        });
    return result;
}

UserStatistics RecordStore::statistics(const string& username) const
{
    UserStatistics stats;
    stats.username = username;

    for (const PracticeRecord& record : m_records)
    {
        if (record.username != username) continue;

        if (record.startTime > stats.lastPractice)
        {
            stats.lastPractice = record.startTime;
        }

        // 重做会话单独计数，不重复算正确率
        if (record.redoSession)
        {
            ++stats.redoSessionCount;
            stats.redoQuestionCount += static_cast<int>(record.questions.size());
            continue;
        }

        ++stats.sessionCount;

        for (const QuestionRecord& q : record.questions)
        {
            const bool corrected = q.redone;
            const bool areaRight = q.areaRight || corrected;
            const bool perimeterRight = q.perimeterRight || corrected;
            const bool fullMark = areaRight && perimeterRight;
            const int score = corrected
                ? FULL_SCORE
                : (areaRight ? 5 : 0) + (perimeterRight ? 5 : 0);

            ++stats.questionCount;
            stats.totalScore += score;
            stats.fullScore += FULL_SCORE;
            stats.totalTime += q.elapsed;

            if (areaRight) ++stats.areaRightCount;
            if (perimeterRight) ++stats.perimeterRightCount;
            if (fullMark) ++stats.fullMarkCount;
        }
    }

    if (stats.fullScore > 0)
    {
        stats.accuracy = 100.0 * stats.totalScore / stats.fullScore;
    }
    if (stats.questionCount > 0)
    {
        stats.fullMarkRate = 100.0 * stats.fullMarkCount / stats.questionCount;
        stats.avgTime = stats.totalTime / stats.questionCount;
    }
    return stats;
}

vector<UserStatistics> RecordStore::statisticsForAll() const
{
    const map<string, vector<PracticeRecord>> groups = groupByUser();

    vector<UserStatistics> result;
    result.reserve(groups.size());
    for (const auto& item : groups)
    {
        result.push_back(statistics(item.first));
    }
    return result;
}

map<string, vector<PracticeRecord>>
RecordStore::groupByUser() const
{
    map<string, vector<PracticeRecord>> groups;

    for (const PracticeRecord& record : m_records)
    {
        groups[record.username].push_back(record);
    }
    return groups;
}

map<string, vector<QuestionRecord>>
RecordStore::groupByShapeType(const string& username) const
{
    map<string, vector<QuestionRecord>> groups;

    for (const PracticeRecord& record : m_records)
    {
        if (record.username != username) continue;
        if (record.redoSession) continue;

        for (const QuestionRecord& q : record.questions)
        {
            QuestionRecord adjusted = q;
            if (adjusted.redone)
            {
                adjusted.areaRight = true;
                adjusted.perimeterRight = true;
                adjusted.score = FULL_SCORE;
            }

            const string key = adjusted.shapeName.empty()
                ? adjusted.typeCode
                : adjusted.shapeName;
            groups[key].push_back(move(adjusted));
        }
    }
    return groups;
}

map<string, vector<PracticeRecord>>
RecordStore::groupByDate(const string& username) const
{
    map<string, vector<PracticeRecord>> groups;

    for (const PracticeRecord& record : m_records)
    {
        if (record.username != username) continue;

        const string key = record.startTime.size() >= 10
            ? record.startTime.substr(0, 10)
            : string("未知日期");
        groups[key].push_back(record);
    }
    return groups;
}

vector<QuestionRecord> RecordStore::sortedQuestions(const string& username,
                                                    QuestionSort mode) const
{
    vector<QuestionRecord> result = getAllQuestions(username);

    switch (mode)
    {
    case QuestionSort::TimeAsc:
        stable_sort(result.begin(), result.end(),
            [](const QuestionRecord& a, const QuestionRecord& b)
            {
                if (a.time != b.time) return a.time < b.time;
                if (a.sessionId != b.sessionId) return a.sessionId < b.sessionId;
                return a.questionIndex < b.questionIndex;
            });
        break;

    case QuestionSort::ScoreDesc:
        stable_sort(result.begin(), result.end(),
            [](const QuestionRecord& a, const QuestionRecord& b)
            {
                if (a.score != b.score) return a.score > b.score;
                return a.time < b.time;
            });
        break;

    case QuestionSort::ElapsedAsc:
        stable_sort(result.begin(), result.end(),
            [](const QuestionRecord& a, const QuestionRecord& b)
            {
                if (fabs(a.elapsed - b.elapsed) > 1e-9)
                    return a.elapsed < b.elapsed;
                return a.time < b.time;
            });
        break;

    case QuestionSort::TypeAsc:
        stable_sort(result.begin(), result.end(),
            [](const QuestionRecord& a, const QuestionRecord& b)
            {
                if (a.shapeName != b.shapeName) return a.shapeName < b.shapeName;
                return a.time < b.time;
            });
        break;
    }

    return result;
}

vector<PracticeRecord> RecordStore::sortedSessions(const string& username,
                                                   SessionSort mode) const
{
    vector<PracticeRecord> result = getSessions(username);

    switch (mode)
    {
    case SessionSort::TimeAsc:
        sort(result.begin(), result.end(),
            [](const PracticeRecord& a, const PracticeRecord& b)
            {
                if (a.startTime != b.startTime) return a.startTime < b.startTime;
                return a.sessionId < b.sessionId;
            });
        break;

    case SessionSort::ScoreDesc:
        sort(result.begin(), result.end(),
            [](const PracticeRecord& a, const PracticeRecord& b)
            {
                if (a.totalScore != b.totalScore) return a.totalScore > b.totalScore;
                if (fabs(a.accuracy - b.accuracy) > 1e-9)
                    return a.accuracy > b.accuracy;
                return a.startTime > b.startTime;
            });
        break;

    case SessionSort::AccuracyDesc:
        sort(result.begin(), result.end(),
            [](const PracticeRecord& a, const PracticeRecord& b)
            {
                if (fabs(a.accuracy - b.accuracy) > 1e-9)
                    return a.accuracy > b.accuracy;
                if (a.totalScore != b.totalScore) return a.totalScore > b.totalScore;
                return a.startTime > b.startTime;
            });
        break;

    case SessionSort::TimeDesc:
    default:
        break;
    }

    return result;
}

vector<UserStatistics> RecordStore::rankByAccuracy() const
{
    vector<UserStatistics> all = statisticsForAll();

    sort(all.begin(), all.end(),
        [](const UserStatistics& a, const UserStatistics& b)
        {
            if (fabs(a.accuracy - b.accuracy) > 1e-9)
                return a.accuracy > b.accuracy;
            if (fabs(a.avgTime - b.avgTime) > 1e-9)
                return a.avgTime < b.avgTime;
            if (a.questionCount != b.questionCount)
                return a.questionCount > b.questionCount;
            return a.username < b.username;
        });

    for (size_t i = 0; i < all.size(); ++i)
    {
        all[i].rank = static_cast<int>(i) + 1;
    }
    return all;
}

vector<UserStatistics> RecordStore::rankByTime() const
{
    vector<UserStatistics> all = statisticsForAll();

    sort(all.begin(), all.end(),
        [](const UserStatistics& a, const UserStatistics& b)
        {
            if (fabs(a.avgTime - b.avgTime) > 1e-9)
                return a.avgTime < b.avgTime;
            if (fabs(a.accuracy - b.accuracy) > 1e-9)
                return a.accuracy > b.accuracy;
            if (a.questionCount != b.questionCount)
                return a.questionCount > b.questionCount;
            return a.username < b.username;
        });

    for (size_t i = 0; i < all.size(); ++i)
    {
        all[i].rank = static_cast<int>(i) + 1;
    }
    return all;
}

int RecordStore::rankOfUserByAccuracy(const string& username) const
{
    for (const UserStatistics& stats : rankByAccuracy())
    {
        if (stats.username == username) return stats.rank;
    }
    return 0;
}

int RecordStore::rankOfUserByTime(const string& username) const
{
    for (const UserStatistics& stats : rankByTime())
    {
        if (stats.username == username) return stats.rank;
    }
    return 0;
}

bool RecordStore::markRedone(const string& sessionId, int questionIndex, bool correct)
{
    for (PracticeRecord& record : m_records)
    {
        if (record.sessionId != sessionId) continue;

        if (questionIndex < 0 ||
            questionIndex >= static_cast<int>(record.questions.size()))
        {
            return false;
        }

        // 重做正确才标记原题为已掌握
        if (correct)
        {
            record.questions[static_cast<size_t>(questionIndex)].redone = true;
        }
        return true;
    }
    return false;
}

QuestionRecord RecordStore::makeQuestionRecord(const Shape& shape,
                                               const string& sessionId,
                                               const string& username,
                                               bool redo)
{
    QuestionRecord q;
    q.sessionId = sessionId;
    q.username = username;
    q.time = util::nowString();
    q.typeCode = shape.typeCode();
    q.shapeName = shape.getName();
    q.params = shape.parameters();
    q.correctArea = shape.area();
    q.correctPerimeter = shape.perimeter();
    q.userArea = shape.getUserArea();
    q.userPerimeter = shape.getUserPerimeter();
    q.areaRight = shape.isAreaRight();
    q.perimeterRight = shape.isPerimeterRight();
    q.score = shape.getScore();
    q.elapsed = shape.getElapsedSeconds();
    q.redo = redo;
    q.redone = false;
    return q;
}

PracticeRecord RecordStore::makePracticeRecord(const string& username,
                                               const string& sessionId,
                                               const string& startTime,
                                               const ShapeQuestionBank& bank,
                                               bool redoSession)
{
    PracticeRecord record;
    record.username = username;
    record.sessionId = sessionId;
    record.startTime = startTime;
    record.redoSession = redoSession;

    for (int i = 0; i < bank.getCount(); ++i)
    {
        Shape* shape = bank[i];
        if (shape == nullptr) continue;

        QuestionRecord q = makeQuestionRecord(*shape, sessionId, username, redoSession);
        q.questionIndex = static_cast<int>(record.questions.size());
        record.questions.push_back(move(q));
    }

    recalculateRecord(record);
    return record;
}

void RecordStore::runReview(const string& username) const
{
    while (true)
    {
        const vector<PracticeRecord> sessions = getSessions(username);

        printLine();
        cout << "【回看】" << username << " 的练习记录（共 "
             << sessions.size() << " 次）" << endl;

        if (sessions.empty())
        {
            cout << "还没有练习记录，先去做一次练习吧。" << endl;
            printLine();
            return;
        }

        cout << "  序号  开始时间            题数  得分      得分率   总用时" << endl;
        for (size_t i = 0; i < sessions.size(); ++i)
        {
            const PracticeRecord& s = sessions[i];
            cout << "  " << setw(3) << (i + 1) << "  "
                 << s.startTime << "  "
                 << setw(3) << s.questionCount << "  "
                 << s.totalScore << "/" << s.fullScore << "  "
                 << fixed << setprecision(1) << s.accuracy << "%  "
                 << util::formatDuration(s.totalTime);
            if (s.redoSession) cout << "  [错题重做]";
            cout << endl;
        }

        int choice = 0;
        if (!readInt("请选择要回看的练习序号（0 返回）：",
                     0, static_cast<int>(sessions.size()), choice))
        {
            return;
        }
        if (choice == 0) return;

        if (!reviewSession(username, sessions[static_cast<size_t>(choice - 1)].sessionId))
        {
            return;
        }
    }
}

bool RecordStore::reviewSession(const string& username,
                                const string& sessionId) const
{
    PracticeRecord session;
    if (!getSession(sessionId, session))
    {
        cout << "找不到这次练习记录。" << endl;
        return true;
    }
    if (session.username != username)
    {
        cout << "这次练习不属于当前用户。" << endl;
        return true;
    }
    if (session.questions.empty())
    {
        cout << "这次练习没有题目记录。" << endl;
        return true;
    }

    size_t index = 0;
    while (true)
    {
        const QuestionRecord& q = session.questions[index];
        unique_ptr<Shape> shape = rebuildShape(q);

        printLine();
        cout << "第 " << (index + 1) << " / " << session.questions.size() << " 题";
        if (q.redo) cout << "（错题重做）";
        cout << "    作答时间：" << q.time << endl;

        if (shape)
        {
            cout << *shape << endl;
            cout << "  公式提示：" << shape->formulaHint() << endl;
        }
        else
        {
            cout << "  " << q.shapeName << "（题目参数无法还原）" << endl;
        }

        cout << fixed << setprecision(2);
        cout << "  我的答案：面积 = " << q.userArea
             << "，周长 = " << q.userPerimeter << endl;
        cout << "  正确答案：面积 = " << q.correctArea
             << "，周长 = " << q.correctPerimeter << endl;
        cout << "  面积 " << (q.areaRight ? "√" : "×")
             << "   周长 " << (q.perimeterRight ? "√" : "×")
             << "   得分 " << q.score << " / " << FULL_SCORE
             << "   用时 " << util::formatDuration(q.elapsed) << endl;

        if (q.redone)
        {
            cout << "  （这道错题已经重做正确）" << endl;
        }

        cout << "  操作：p 上一题   n 下一题   j 跳转   q 退出" << endl;

        string command;
        if (!readLineText("请选择：", command)) return false;
        command = util::toLower(command);

        if (command == "q")
        {
            return true;
        }
        else if (command == "p")
        {
            if (index == 0) cout << "  已经是第一题了。" << endl;
            else --index;
        }
        else if (command == "n")
        {
            if (index + 1 >= session.questions.size())
                cout << "  已经是最后一题了。" << endl;
            else
                ++index;
        }
        else if (command == "j")
        {
            int target = 0;
            const string prompt = "跳到第几题（1~" +
                to_string(session.questions.size()) + "）：";
            if (!readInt(prompt, 1, static_cast<int>(session.questions.size()), target))
            {
                return false;
            }
            index = static_cast<size_t>(target - 1);
        }
        else
        {
            cout << "  只能输入 p / n / j / q。" << endl;
        }
    }
}

void RecordStore::runRedo(const string& username)
{
    while (true)
    {
        const vector<QuestionRecord> wrong = getWrongQuestions(username, false);

        printLine();
        cout << "【错题重做】" << username << " 当前有 "
             << wrong.size() << " 道错题需要重做。" << endl;

        if (wrong.empty())
        {
            cout << "太棒了，错题本已经清空！" << endl;
            printLine();
            return;
        }

        for (size_t i = 0; i < wrong.size(); ++i)
        {
            const QuestionRecord& q = wrong[i];
            unique_ptr<Shape> shape = rebuildShape(q);

            cout << "  " << (i + 1) << ". [" << q.time << "] ";
            if (shape) cout << *shape;
            else cout << "【" << q.shapeName << "】";

            cout << "  我的：面积 " << util::formatNumber(q.userArea)
                 << "，周长 " << util::formatNumber(q.userPerimeter)
                 << "  正确：面积 " << util::formatNumber(q.correctArea)
                 << "，周长 " << util::formatNumber(q.correctPerimeter)
                 << "  得分 " << q.score << "/" << FULL_SCORE << endl;
        }

        int choice = 0;
        if (!readInt("1 全部重做   2 选择一道重做   0 返回：", 0, 2, choice))
        {
            return;
        }
        if (choice == 0) return;

        vector<QuestionRecord> selected;
        if (choice == 1)
        {
            selected = wrong;
        }
        else
        {
            int index = 0;
            if (!readInt("请选择要重做的错题序号：",
                         1, static_cast<int>(wrong.size()), index))
            {
                return;
            }
            selected.push_back(wrong[static_cast<size_t>(index - 1)]);
        }

        redoSelected(username, selected);
    }
}

void RecordStore::redoSelected(const string& username,
                               const vector<QuestionRecord>& selected)
{
    ShapeQuestionBank bank("错题重做");
    vector<QuestionRecord> originals;

    for (const QuestionRecord& q : selected)
    {
        Shape* shape = ShapeQuestionBank::createShapeByType(q.typeCode, q.params);
        if (shape == nullptr)
        {
            cout << "  跳过一道无法还原的题目：" << q.shapeName << endl;
            continue;
        }
        bank.addQuestion(shape);
        originals.push_back(q);
    }

    if (bank.getCount() == 0)
    {
        cout << "没有可以重做的题目。" << endl;
        return;
    }

    cout << "本次将重做 " << bank.getCount() << " 道错题。" << endl;

    const string sessionId = newSessionId(username);
    const string startTime = util::nowString();

    vector<bool> correctFlags;
    correctFlags.reserve(static_cast<size_t>(bank.getCount()));

    for (int i = 1; i <= bank.getCount(); ++i)
    {
        if (!bank.answerQuestion(i))
        {
            cout << "输入结束，本次重做没有完成，不保存记录。" << endl;
            return;
        }

        Shape* shape = bank[i - 1];
        correctFlags.push_back(shape != nullptr && shape->isFullMark());
    }

    PracticeRecord record = makePracticeRecord(
        username, sessionId, startTime, bank, true);

    if (!addPractice(record))
    {
        cout << "本次重做记录生成失败，没有保存。" << endl;
        return;
    }

    int correctCount = 0;
    for (size_t i = 0; i < correctFlags.size(); ++i)
    {
        if (!correctFlags[i]) continue;

        ++correctCount;
        markRedone(originals[i].sessionId, originals[i].questionIndex, true);
    }

    const bool saved = save();

    printLine();
    cout << "本次重做完成：共 " << bank.getCount()
         << " 题，重做正确 " << correctCount << " 题。" << endl;

    if (saved)
    {
        cout << "重做记录已保存，做对的错题会从错题本中移除。" << endl;
    }
    else
    {
        cout << "警告：记录文件保存失败，请检查 data 目录是否可写。" << endl;
    }
}

int RecordStore::sessionCount() const
{
    return static_cast<int>(m_records.size());
}

int RecordStore::questionCount() const
{
    int count = 0;
    for (const PracticeRecord& record : m_records)
    {
        count += static_cast<int>(record.questions.size());
    }
    return count;
}

const string& RecordStore::getFilePath() const
{
    return m_filePath;
}
