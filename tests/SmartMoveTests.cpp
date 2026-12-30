#include "ai/SmartMove.h"
#include <SFML/Graphics/Rect.hpp>
#include <cassert>
#include <cmath>
#include <iostream>

using Point = sf::Vector2f;
using Kind = BlastMap::Kind;

static void repeatedSearch() {
    BlastMap map;
    map.width = 3;
    map.cells.resize(3);
    Navigation nav;
    assert(nav.update(map, 0, STAND));
    assert(nav.chase.next[2] == 1);
    assert(!nav.update(map, 0, STAND));
    map.cells[1].kind = Kind::Wall;
    assert(nav.update(map, 0, STAND));
    assert(nav.chase.next[2] == -1);
    map.cells[1].kind = Kind::Floor;
    assert(nav.update(map, 0, STAND));
    assert(nav.chase.next[2] == 1);
}

static void selectiveCache() {
    BlastMap map;
    map.width = 7;
    map.cells.resize(21);
    Navigation nav;
    nav.update(map, 8, RIGHT);
    nav.update(map, 8, UP);
    assert(nav.chase.builds == 1 && nav.ghost.builds == 1 && nav.escape.builds == 1);
    assert(nav.ambush.builds == 2 && nav.flank.builds == 2);
    nav.update(map, 9, UP);
    assert(nav.chase.builds == 2 && nav.ghost.builds == 2 && nav.escape.builds == 1);
    map.cells[15].kind = Kind::Box;
    nav.update(map, 9, UP);
    assert(nav.escape.builds == 2 && nav.ghostEscape.builds == 1 && nav.ghost.builds == 2);
    map.cells[16].kind = Kind::Pickup;
    assert(!nav.update(map, 9, UP));
}

static void tactics() {
    BlastMap map;
    map.width = 7;
    map.cells.resize(21);
    Navigation nav;
    nav.update(map, 8, RIGHT);
    SmartMove ai;
    ai.behavior = Behavior::Hunt;
    assert(ai.choose(nav, map, 10) == 9);
    ai.behavior = Behavior::Ambush;
    assert(ai.choose(nav, map, 10) == 11);
    ai.behavior = Behavior::Flank;
    assert(nav.flank.goal == 4 && ai.choose(nav, map, 11) == 4);
    ai.behavior = Behavior::Evade;
    assert(nav.chase.distance[ai.choose(nav, map, 10)] > nav.chase.distance[10]);
    ai.behavior = Behavior::Ghost;
    map.cells[9].kind = Kind::Box;
    nav.update(map, 8, RIGHT);
    assert(ai.choose(nav, map, 10) == 9);
    assert(nav.chase.next[10] != 9);
    map.cells[9].kind = Kind::Wall;
    nav.update(map, 8, RIGHT);
    assert(ai.choose(nav, map, 10) != 9);

    map.cells.assign(21, {});
    map.cells[9] = {Kind::Bomb, 46};
    map.forecast(2);
    nav.update(map, 12, LEFT);
    ai.behavior = Behavior::Hunt;
    // A predicted blast is avoided even before the old 45-tick threshold.
    assert(ai.choose(nav, map, 10) != 11);
    map.cells[9].ticks = 45;
    map.forecast(2);
    assert(!nav.update(map, 12, LEFT));
    assert(ai.choose(nav, map, 10) == 3 || ai.choose(nav, map, 10) == 17);
    assert(ai.choose(nav, map, 3) != 10);
    ai.destination = 10;
    auto retreat = ai.nextStep(nav, map, 3, {210, 46}, 60, 4);
    assert(retreat.y < 0);
}

static void escapeRoutes() {
    BlastMap map;
    map.width = 6;
    map.cells.resize(6);
    map.cells[0] = {Kind::Bomb, 40};
    map.cells[1] = {Kind::Bomb, 80};
    map.cells[3].kind = Kind::Pickup;
    map.forecast(2);
    Navigation nav;
    nav.update(map, 5, STAND);
    SmartMove ai;
    ai.behavior = Behavior::Hunt;
    assert(ai.choose(nav, map, 2) == 3);
    assert(ai.choose(nav, map, 1) == 2);
    assert(nav.escape.distance[0] == -1);
    // Follow the escape path all the way out of the chain reaction.
    Point center{90, 30};
    for (int i = 0; i < 36; ++i)
        center += ai.nextStep(nav, map, int(center.x / 60), center, 60, 5);
    assert(center == Point(270, 30));

    map.cells[3].kind = Kind::Box;
    nav.update(map, 5, STAND);
    assert(ai.choose(nav, map, 2) == 2);
    ai.behavior = Behavior::Ghost;
    assert(ai.choose(nav, map, 2) == 3);
    map.cells[3].kind = Kind::Flame;
    nav.update(map, 5, STAND);
    assert(ai.choose(nav, map, 2) == 2);

    // A new threat makes the existing waypoint lead toward the bomb.
    map.cells.assign(6, {});
    map.cells[0] = {Kind::Bomb, 30};
    map.forecast(2);
    nav.update(map, 5, STAND);
    ai.destination = 1;
    assert(ai.nextStep(nav, map, 2, {145, 30}, 60, 4).x > 0);
}

static void arrivalTimes() {
    BlastMap map;
    map.width = 7;
    map.cells.resize(7);
    map.cells[3].ticks = 60;
    map.cells[2].ticks = 24;
    map.cells[4].ticks = 60;
    map.cells[5].ticks = 60;
    SmartMove ai;
    ai.behavior = Behavior::Hunt;
    // A fast enemy can clear the short route. A slow enemy needs the longer one.
    assert(ai.timedEscape(map, 3, 60, 6, 18.75f) == 2);
    assert(ai.timedEscape(map, 3, 60, 3, 18.75f) == 4);
    Navigation nav;
    nav.update(map, 0, LEFT);
    Point center(210, 30);
    for (int tick = 0; tick < 60; ++tick) {
        center += ai.nextStep(nav, map, int(center.x / 60), center, 60, 3);
        for (auto& c : map.cells)
            if (c.ticks > 0 && c.ticks < map.safe())
                --c.ticks;
    }
    assert(center == Point(390, 30));
    map.cells.assign(7, {Kind::Wall});
    map.cells[3] = {Kind::Floor, 20};
    map.cells[4] = {Kind::Flame, map.safe(), CENTER_EXPLOSION, 5};
    assert(ai.timedEscape(map, 3, 60, 4, 18.75f) == 3);
    map.cells[4].clearAt = 10;
    assert(ai.timedEscape(map, 3, 60, 4, 18.75f) == -1);
    map.cells[4] = {Kind::Floor};
    assert(ai.timedEscape(map, 3, 60, 4, 18.75f) == 4);
}

static void corner(Point incoming, Point outgoing, float speed) {
    const Point bend(150, 150), start = bend - incoming, end = bend + outgoing;
    auto index = [](Point p) { return int(p.y / 60) * 5 + int(p.x / 60); };
    BlastMap map;
    map.width = 5;
    map.cells.assign(25, {Kind::Wall});
    for (auto p : {start, bend, end})
        map.cells[index(p)].kind = Kind::Floor;
    Navigation nav;
    nav.update(map, index(end), STAND);
    SmartMove move;
    move.behavior = Behavior::Hunt;
    auto wallCenter = start + outgoing;
    sf::FloatRect wall({wallCenter.x - 30, wallCenter.y - 30}, {60, 60});
    Point position = start - Point(30, 40);
    bool turned = false;
    for (int frame = 0; frame < 100; ++frame) {
        const auto center = position + Point(26.25f, 43.75f);
        if (center == bend)
            turned = true;
        if (center == end) {
            assert(turned);
            return;
        }
        auto delta = move.nextStep(nav, map, index(center), center, 60, speed);
        assert(delta.x == 0 || delta.y == 0);
        assert(std::abs(delta.x) + std::abs(delta.y) <= speed);
        position += delta;
        sf::FloatRect body({position.x + 7.5f, position.y + 25.f}, {37.5f, 37.5f});
        assert(!body.findIntersection(wall));
    }
    assert(false && "Failed to reach the robot");
}

int main() {
    repeatedSearch();
    selectiveCache();
    tactics();
    escapeRoutes();
    arrivalTimes();
    for (float speed : {3.199968f, 3.599964f, 3.99996f, 7.f}) {
        for (float x : {-60.f, 60.f}) {
            for (float y : {-60.f, 60.f}) {
                corner({x, 0}, {0, y}, speed);
                corner({0, y}, {x, 0}, speed);
            }
        }
    }
    std::cout << "Route cache, tactics, danger avoidance and 32 turns passed\n";
}
