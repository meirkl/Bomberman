#pragma once
#include <algorithm>
#include <charconv>
#include <istream>
#include <string>
#include <vector>

struct ScoreRow {
    std::string date, name;
    std::size_t points;
};

inline std::vector<ScoreRow> rankedScores(std::istream& in) {
    std::vector<ScoreRow> rows;
    for (std::string line; std::getline(in, line);) {
        line.erase(line.find_last_not_of(" \t\r") + 1);
        auto start = line.find_first_not_of(" \t");
        auto space = line.find_first_of(" \t", start);
        auto name = line.find_first_not_of(" \t", space);
        auto end = line.rfind(" - ");
        if (end == std::string::npos || name >= end)
            continue;
        std::size_t points;
        auto last = line.data() + line.size();
        auto parsed = std::from_chars(line.data() + end + 3, last, points);
        if (parsed.ec == std::errc{} && parsed.ptr == last)
            rows.push_back({line.substr(start, space - start), line.substr(name, end - name), points});
    }
    std::stable_sort(rows.begin(), rows.end(),
                     [](const auto& a, const auto& b) { return a.points > b.points; });
    return rows;
}
