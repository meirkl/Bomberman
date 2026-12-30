#include "app/LevelSelect.h"
#include "app/GameBoard.h"
#include <format>
#include <iostream>

namespace {
using C = sf::Color;
using P = sf::Vector2f;
using arcade::panel;
const C gold(255, 208, 64), white(246, 249, 255), sky(171, 198, 242), mint(87, 237, 188), ink(7, 15, 33);

C difficultyColor(const std::string& label) {
    if (label.starts_with("Normal"))
        return {102, 194, 255};
    if (label == "Hard")
        return {255, 173, 80};
    if (label == "Expert")
        return {255, 119, 135};
    if (label == "Master")
        return {218, 152, 255};
    return mint;
}

struct Preview {
    sf::VertexArray map{sf::PrimitiveType::Triangles};
    size_t enemies;
    explicit Preview(const Level& level) : enemies(level.enemies.size()) {
        const auto& grid = level.tiles;
        float unit = std::min(248.f / grid.width(), 148.f / grid.height());
        P origin{(286 - grid.width() * unit) / 2, 160 - grid.height() * unit / 2};
        auto square = [&](P position, C color, float factor) {
            P center = origin + (position / Grid::side + P(.5f, .5f)) * unit;
            float r = factor * unit / 2;
            for (P d : {P(-r, -r), P(r, -r), P(r, r), P(-r, -r), P(r, r), P(-r, r)})
                map.append({center + d, color});
        };
        for (const auto& tile : grid) {
            if (tile.kind() == TileKind::Wall)
                square(tile.getPosition(), {85, 115, 164}, .93f);
            if (tile.kind() == TileKind::Box)
                square(tile.getPosition(), {190, 128, 83}, .88f);
        }
        for (const auto& enemy : level.enemies)
            square(grid.at(grid.index(enemy->collisionCenter())).getPosition(), {255, 78, 105},
                   enemy->health() > 1 ? 2.f : 1.25f);
        square(grid.at(grid.index(level.player->collisionCenter())).getPosition(), gold, 1.5f);
    }
};

void drawLevels(sf::RenderTarget& t, const sf::Font& font, const LevelLoader& levels,
                const std::vector<Preview>& maps, const StageRecords& records, int selected,
                bool failed) {
    P size(t.getSize());
    const float scale = std::min(size.x / 1600, size.y / 1000);
    auto extent = size / scale;
    t.setView(sf::View({800, 500}, extent));
    panel(t, {{800 - extent.x / 2, 500 - extent.y / 2}, {extent.x, extent.y}}, 0, {17, 35, 70},
          {4, 9, 22});
    auto text = [&](const std::string& s, float x, float y, float h, C color) {
        arcade::label(font, t, scale, s, x, y, h, color, true);
    };
    text("LEVEL SELECT", 800, 59, 55, gold);
    text("Practice any stage. Only campaign runs unlock Continue.", 800, 119, 23, sky);
    int first = selected / LevelGrid::capacity * LevelGrid::capacity;
    for (int i = first; i < std::min(first + LevelGrid::capacity, int(maps.size())); ++i) {
        auto r = LevelGrid::card(i - first);
        float x = r.position.x, y = r.position.y, c = x + r.size.x / 2;
        const auto& stage = levels.stage(i + 1);
        const auto it = records.find(stage.path);
        auto rec = it == records.end() ? StageRecord{} : it->second;
        bool active = i == selected;
        panel(t, r, 18, active ? gold : C(72, 101, 154), active ? C(251, 153, 24) : C(36, 57, 99));
        float inset = active ? 4 : 2;
        panel(t, {{x + inset, y + inset}, {r.size.x - 2 * inset, r.size.y - 2 * inset}}, 16,
              active ? C(51, 72, 111) : C(29, 48, 86), {13, 24, 49});
        text(std::format("{:02}", i + 1), x + 33, y + 36, 25, active ? gold : sky);
        text(stage.name, c + 19, y + 36, 23, white);
        panel(t, {{x + 12, y + 74}, {262, 172}}, 8, ink, ink);
        sf::RenderStates states;
        states.transform.translate({x, y});
        t.draw(maps[i].map, states);
        text(stage.difficulty, c, y + 60, 17, difficultyColor(stage.difficulty));
        text(std::format("{} enemies    /    {}:{:02}", maps[i].enemies, stage.seconds / 60,
                         stage.seconds % 60),
             c, y + 267, 19, sky);
        text(rec.practiceBest ? std::format("Best  {}", *rec.practiceBest) : "Best  --", c, y + 301, 22,
             white);
        text(failed              ? "Offline"
             : rec.practiceClear ? "Practice clear"
             : rec.campaignClear ? "Campaign clear"
                                 : "Uncleared",
             c, y + 330, 17, rec.practiceClear || rec.campaignClear ? mint : sky);
    }
    text(failed ? "Progress unavailable. Practice is still playable."
                : "Arrow keys   Move          Enter   Practice          Esc   Back",
         800, 952, 22, failed ? gold : sky);
}
} // namespace

void LevelSelect::run() {
    LevelLoader levels;
    std::vector<Preview> maps;
    Session session;
    for (; session.stage <= levels.count(); ++session.stage) {
        auto level = levels.load(session);
        if (!level)
            throw std::runtime_error(level.error());
        maps.emplace_back(*level);
    }
    StageRecords records;
    bool failed = false;
    auto refresh = [&] {
        try {
            records = ScoreRepository().records();
            failed = false;
        } catch (const std::exception& e) {
            std::cerr << "Cannot load practice records: " << e.what() << '\n';
            failed = true;
        }
    };
    refresh();
    int selected = int(continueStage(levels, records)) - 1, pressed = -1;
    int count = int(maps.size());
    auto hit = [&](int x, int y) {
        int first = selected / LevelGrid::capacity * LevelGrid::capacity;
        int index = LevelGrid::hit(m_window.mapPixelToCoords({x, y}),
                                   std::min(count - first, LevelGrid::capacity));
        return index < 0 ? -1 : first + index;
    };
    showUntilBack(
        [&](P) {
            pressed = -1;
            drawLevels(m_window, resources.uiFont(), levels, maps, records, selected, failed);
        },
        [&](const sf::Event& e) {
            int before = selected;
            bool play = false;
            if (e.is<sf::Event::FocusLost>())
                pressed = -1;
            if (auto keyEvent = e.getIf<sf::Event::KeyPressed>()) {
                using K = sf::Keyboard::Key;
                auto key = keyEvent->code;
                if (key == K::Left || key == K::A)
                    selected = (selected + count - 1) % count;
                if (key == K::Right || key == K::D || key == K::Tab)
                    selected = (selected + 1) % count;
                if (key == K::Up || key == K::W)
                    selected = std::max(0, selected - LevelGrid::columns);
                if (key == K::Down || key == K::S)
                    selected = std::min(count - 1, selected + LevelGrid::columns);
                play = key == K::Enter;
            }
            if (auto motion = e.getIf<sf::Event::MouseMoved>()) {
                int hover = hit(motion->position.x, motion->position.y);
                if (hover >= 0)
                    selected = hover;
            }
            if (auto button = e.getIf<sf::Event::MouseButtonPressed>();
                button && button->button == sf::Mouse::Button::Left)
                pressed = hit(button->position.x, button->position.y);
            if (auto button = e.getIf<sf::Event::MouseButtonReleased>();
                button && button->button == sf::Mouse::Button::Left) {
                int target = hit(button->position.x, button->position.y);
                play = target >= 0 && target == pressed;
                pressed = -1;
                if (play)
                    selected = target;
            }
            if (play) {
                resources.playSound(SoundId::Click);
                GameBoard(m_window, resources, selected + 1, RunMode::Practice).run();
                resources.stopSound(SoundId::Music);
                refresh();
            }
            return play || selected != before;
        });
}
