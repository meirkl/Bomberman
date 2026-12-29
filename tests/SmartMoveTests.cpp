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
	robot->resetTile();
	enemy->resetTile();
	move.BFS(robot, enemy);
	assert(move.pathExist());
	robot->m_adjacencyList.clear();
	robot->resetTile();
	enemy->resetTile();
	move.BFS(robot, enemy);
	assert(!move.pathExist());
	robot->addAdjacent({ RIGHT, enemy });
	robot->resetTile();
	enemy->resetTile();
	move.BFS(robot, enemy);
	assert(move.pathExist());
}

int main()
{
	repeatedSearch();
}
