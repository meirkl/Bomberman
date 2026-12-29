#include "app/Leaderboard.h"
#include <cassert>
#include <sstream>

int main() {
    std::istringstream data("\nmalformed\n1/1/2025 bad - 400xyz\n"
                            "\t\t29/6/2017 one has no name - 0\r\n"
                            "1/1/2025 Zoë - A - 100\n2/1/2025 B - 100\n"
                            "3/1/2025 C - 54100\n");
    auto rows = rankedScores(data);
    assert(rows.size() == 4 && rows[0].points == 54100);
    assert(rows[1].name == "Zoë - A" && rows[2].name == "B");
    assert(rows[3].date == "29/6/2017" && rows[3].name == "one has no name" && rows[3].points == 0);
    assert(rankedScores(data).empty());
}
