#include "infrastructure/ScoreRepository.h"
#include <cassert>
#include <fstream>
#include <chrono>

int main() {
    namespace fs = std::filesystem;
    auto dir = fs::path("score-test-" +
                        std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    fs::create_directory(dir);
    auto db = dir / "data/scores.db", legacy = dir / "score.txt";
    std::ofstream(legacy) << "\nmalformed\n1/1/2025 bad - 400xyz\n"
                             "\t\t29/6/2017 one has no name - 0\r\n"
                             "1/1/2025 Zoë - A - 100\n2/1/2025 B - 100\n"
                             "3/1/2025 C - 54100\n";
    const auto bytes = fs::file_size(legacy);
    auto rows = ScoreRepository(db, legacy).ranked(6);
    assert(rows.size() == 4 && rows[0].points == 54100 && !rows[0].stats);
    assert(rows[1].name == "Zoë - A" && rows[2].name == "B");
    assert(rows[3].date == "29/6/2017" && rows[3].name == "one has no name" && rows[3].points == 0);
    ScoreRepository(db, legacy).save({"1/2/2026", "O'Brien", 54100, RunStats{3, 10302, true}});
    rows = ScoreRepository(db, legacy).ranked(6);
    assert(rows.size() == 5 && rows[1].name == "O'Brien" && rows[1].stats);
    assert(rows[1].stats->won && rows[1].stats->stage == 3 && rows[1].stats->ticks == 10302);
    {
        ScoreRepository scores(db, legacy);
        assert(scores.count() == 5);
        assert(scores.ranked(1, 1).at(0).name == "O'Brien");
        assert(scores.ranked(2, 2).at(1).name == "B");
        assert(scores.ranked(2, 4).size() == 1 && scores.ranked(2, 5).empty());
        assert(scores.ranked(0).empty());
    }
    {
        ScoreRepository scores(db, legacy);
        assert(scores.records().empty());
        scores.recordPractice("a", 90000, false);
        scores.recordPractice("a", 200, true);
        scores.recordPractice("a", 0, false);
        scores.recordPractice("b", 0, false);
        scores.clearCampaignStage("b");
        scores.clearCampaignStage("b");
        scores.clearCampaignStage("c");
        scores.recordPractice("c", 400, true);
        scores.clearCampaignStage("d");
    }
    {
        ScoreRepository reopened(db, legacy);
        auto records = reopened.records();
        assert(records.size() == 4);
        assert(records.at("a").practiceClear && records.at("a").practiceBest == 90000);
        assert(!records.at("a").campaignClear);
        assert(records.at("b").campaignClear && !records.at("b").practiceClear &&
               records.at("b").practiceBest == 0);
        assert(records.at("c").campaignClear && records.at("c").practiceClear &&
               records.at("c").practiceBest == 400);
        assert(!records.at("d").practiceBest);
        assert(reopened.count() == 5 && reopened.ranked(1).front().points == 54100);
    }
    assert(fs::file_size(legacy) == bytes);
    assert(ScoreRepository(dir / "new.db", dir / "missing").ranked(6).empty());
    if constexpr (sizeof(size_t) == 8) {
        std::ofstream(legacy, std::ios::app) << "1/1/2015 overflow - 18446744073709551615\n";
        try {
            ScoreRepository fail(dir / "retry.db", legacy);
            assert(false);
        } catch (const std::overflow_error&) {
        }
        fs::resize_file(legacy, bytes);
        assert(ScoreRepository(dir / "retry.db", legacy).ranked(6).size() == 4);
    }
    fs::remove_all(dir);
}
