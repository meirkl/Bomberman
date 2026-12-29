// Run from the repository root on macOS, without linking the graphics runtime:
// clang++ -std=c++14 -IBomberman -isystem Bomberman/3rdPartyLibs/include -Wl,-dead_strip tests/SmartMoveTests.cpp Bomberman/SmartMove.cpp Bomberman/Tile.cpp -o /tmp/smart-tests && /tmp/smart-tests
#include "SmartMove.h"
#include <cassert>
#include <iostream>

using Point = sf::Vector2f;

static auto tile(Point center)
{
	return std::make_shared<Tile>(sf::FloatRect(center.x - 30, center.y - 30, 60, 60));
}

static void repeatedSearch()
{
	auto robot = tile({ 30, 30 });
	auto enemy = tile({ 90, 30 });
	SmartMove move;
	robot->addAdjacent({ RIGHT, enemy });
	move.BFS(robot, enemy);
	assert(move.pathExist());
	robot->m_adjacencyList.clear();
	move.BFS(robot, enemy);
	assert(!move.pathExist());
	robot->addAdjacent({ RIGHT, enemy });
	move.BFS(robot, enemy);
	assert(move.pathExist());
}

static void corner(Point incoming, Point outgoing, float speed)
{
	const Point bend(150, 150);
	const auto start = bend - incoming;
	const auto end = bend + outgoing;
	auto from = tile(start);
	auto turn = tile(bend);
	auto robot = tile(end);
	// BFS traverses these two edges backwards from the robot.
	auto reverse = [](Point v) {
		return v.x > 0 ? LEFT : v.x < 0 ? RIGHT : v.y > 0 ? UP : DOWN;
	};
	robot->addAdjacent({ reverse(outgoing), turn });
	turn->addAdjacent({ reverse(incoming), from });
	auto wall = tile(start + outgoing);
	SmartMove move;
	// Altair spawns 10 pixels above the tile. Its scaled hitbox is 37.5 square.
	Point position = start - Point(30, 40);
	const Point hitboxOffset(26.25f, 43.75f);
	bool reachedBend = false;
	for (int frame = 0; frame < 100; ++frame) {
		const auto center = position + hitboxOffset;
		if (center == bend) reachedBend = true;
		if (center == end) {
			assert(reachedBend);
			return;
		}
		auto current = from->getRect().contains(center) ? from :
			turn->getRect().contains(center) ? turn : robot;
		auto delta = move.nextStep(robot, current, center, { speed, speed });
		assert(move.pathExist());
		assert(delta.x == 0 || delta.y == 0);
		assert(std::abs(delta.x) + std::abs(delta.y) <= speed);
		position += delta;
		sf::FloatRect body(position.x + 7.5f, position.y + 25.f, 37.5f, 37.5f);
		assert(!body.intersects(wall->getRect()));
	}
	assert(false && "Failed to reach the robot");
}

int main()
{
	repeatedSearch();
	for (float speed : { 3.99996f, 7.f }) {
		for (float x : { -60.f, 60.f }) {
			for (float y : { -60.f, 60.f }) {
				corner({ x, 0 }, { 0, y }, speed);
				corner({ 0, y }, { x, 0 }, speed);
			}
		}
	}
	std::cout << "Repeated search and 16 corner cases passed.\n";
}
