#include "SmartMove.h"

#include <algorithm>
#include <queue>
#include <vector>

namespace {
	sf::Vector2f tileCenter(const Tile& tile)
	{
		const auto rect = tile.getRect();
		return { rect.left + rect.width / 2.f, rect.top + rect.height / 2.f };
	}

	float clampStep(float distance, float limit)
	{
		return std::max(-limit, std::min(distance, limit));
	}
}

SmartMove::SmartMove()
	: m_pathExist(false)
{
}

void SmartMove::cancelStep()
{
	m_waypoint.reset();
	m_pathExist = false;
}

void SmartMove::BFS(const std::shared_ptr<Tile>& source, const std::shared_ptr<Tile>& target)
{
	cancelStep();
	if (!source || !target) return;

	std::queue<std::shared_ptr<Tile>> pending;
	std::vector<std::shared_ptr<Tile>> visited{ source };
	source->m_status = IN_PROGRES;
	source->m_discovery = 0;
	pending.push(source);

	while (!pending.empty()) {
		auto u = pending.front();
		pending.pop();
		if (u == target) {
			// Searching from the robot makes the enemy's parent its next step.
			m_pathExist = true;
			m_waypoint = u->m_parent;
			break;
		}

		for (const auto& edge : u->m_adjacencyList) {
			auto v = edge.second.lock();
			if (v && v->isEmpty() && v->m_status == NOT_VISTED) {
				v->m_status = IN_PROGRES;
				v->m_discovery = u->m_discovery + 1;
				v->m_parent = u;
				visited.push_back(v);
				pending.push(v);
			}
		}
		u->m_status = VISTED;
	}

	// Other enemies share this board. Clear even the queued, unprocessed tiles.
	for (const auto& tile : visited) tile->resetTile();
}

bool SmartMove::pathExist() const
{
	return m_pathExist;
}

sf::Vector2f SmartMove::nextStep(const std::shared_ptr<Tile>& robot,
	const std::shared_ptr<Tile>& enemy, sf::Vector2f center, sf::Vector2f maxStep)
{
	auto goal = m_waypoint.lock();
	if (!goal || !goal->isEmpty() || center == tileCenter(*goal)) {
		BFS(robot, enemy);
		if (!m_pathExist) return {};

		// Recover alignment at spawn or after wandering off the grid.
		goal = m_waypoint.lock();
		if (center != tileCenter(*enemy)) goal = enemy;
		if (!goal) return {};
		if (!goal->isEmpty()) {
			cancelStep();
			return {};
		}
		m_waypoint = goal;
	}

	const auto delta = tileCenter(*goal) - center;
	if (delta.x != 0.f) return { clampStep(delta.x, maxStep.x), 0.f };
	return { 0.f, clampStep(delta.y, maxStep.y) };
}
