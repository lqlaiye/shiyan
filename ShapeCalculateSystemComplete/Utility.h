#pragma once
// 通用工具函数

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <ctime>
#include <filesystem>
#include <iomanip>
#include <sstream>
#include <string>
#include <system_error>
#include <vector>

using namespace std;

namespace util
{
    inline string trim(const string& text)
    {
        size_t begin = 0;
        size_t end = text.size();
        while (begin < end && isspace(static_cast<unsigned char>(text[begin])))
            ++begin;
        while (end > begin && isspace(static_cast<unsigned char>(text[end - 1])))
            --end;
        return text.substr(begin, end - begin);
    }

    inline string toLower(string text)
    {
        transform(text.begin(), text.end(), text.begin(),
            [](unsigned char c) { return static_cast<char>(tolower(c)); });
        return text;
    }

    inline string toUpper(string text)
    {
        transform(text.begin(), text.end(), text.begin(),
            [](unsigned char c) { return static_cast<char>(toupper(c)); });
        return text;
    }

    inline string formatNumber(double value, int maxDecimals = 2)
    {
        if (!isfinite(value)) return "0";

        ostringstream oss;
        oss << fixed << setprecision(maxDecimals) << value;
        string text = oss.str();

        if (text.find('.') != string::npos)
        {
            while (!text.empty() && text.back() == '0') text.pop_back();
            if (!text.empty() && text.back() == '.') text.pop_back();
        }
        if (text == "-0") text = "0";
        return text;
    }

    inline string formatFixed(double value, int decimals = 2)
    {
        if (!isfinite(value)) value = 0;
        ostringstream oss;
        oss << fixed << setprecision(decimals) << value;
        return oss.str();
    }

    inline struct tm localTime(time_t t)
    {
        struct tm result{};
#if defined(_MSC_VER)
        localtime_s(&result, &t);
#else

        const struct tm* ptr = localtime(&t);
        if (ptr != nullptr) result = *ptr;
#endif
        return result;
    }

    inline string nowString()
    {
        time_t t = time(nullptr);
        struct tm value = localTime(t);
        char buffer[32]{};
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &value);
        return buffer;
    }

    inline string todayString()
    {
        const string now = nowString();
        return now.substr(0, 10);
    }

    inline string compactTime(const string& text)
    {
        string result;
        for (char c : text)
        {
            if (isdigit(static_cast<unsigned char>(c))) result += c;
        }
        return result;
    }

    inline string formatDuration(double seconds)
    {
        if (!isfinite(seconds) || seconds < 0) seconds = 0;

        ostringstream oss;
        if (seconds < 60.0)
        {
            oss << fixed << setprecision(1) << seconds << " 秒";
        }
        else
        {
            const int minutes = static_cast<int>(seconds / 60.0);
            const double rest = seconds - minutes * 60.0;
            oss << minutes << " 分 " << fixed << setprecision(1) << rest << " 秒";
        }
        return oss.str();
    }

    inline bool ensureParentDirectory(const string& filePath)
    {
        const filesystem::path path(filePath);
        if (!path.has_parent_path()) return true;

        error_code ec;
        filesystem::create_directories(path.parent_path(), ec);
        return !ec;
    }

    inline vector<string> split(const string& text, char delimiter)
    {
        vector<string> parts;
        string current;
        for (char c : text)
        {
            if (c == delimiter)
            {
                parts.push_back(current);
                current.clear();
            }
            else
            {
                current += c;
            }
        }
        parts.push_back(current);
        return parts;
    }

    inline string join(const vector<string>& parts, const string& separator)
    {
        string result;
        for (size_t i = 0; i < parts.size(); ++i)
        {
            if (i != 0) result += separator;
            result += parts[i];
        }
        return result;
    }

    inline string fnv1a64(const string& data)
    {
        // FNV-1a 64 位散列
        uint64_t hash = 1469598103934665603ULL;
        for (unsigned char c : data)
        {
            hash ^= static_cast<uint64_t>(c);
            hash *= 1099511628211ULL;
        }

        hash ^= hash >> 33;
        hash *= 0xff51afd7ed558ccdULL;
        hash ^= hash >> 33;
        hash *= 0xc4ceb9fe1a85ec53ULL;
        hash ^= hash >> 33;

        ostringstream oss;
        oss << hex << setw(16) << setfill('0') << hash;
        return oss.str();
    }
}
