#include "GameBoard.h"
#include "Renderer.h"
#include "ResourceManager.h"
#include "DynamicObject.h"
#include "Score.h"

////////////////////////////////////////////////////////////
GameInfo::GameInfo()
	: m_stage("", ResourceManager::getResource().getGameFont(), 80u)
	, m_timer("", ResourceManager::getResource().getGameFont(), 80u)
	, m_score("", ResourceManager::getResource().getGameFont(), 80u)
	, m_enemies("", ResourceManager::getResource().getSideBarFont(), 40u)
	, m_powerUps("", ResourceManager::getResource().getSideBarFont(), 40u)
	, m_level("", ResourceManager::getResource().getGameFont(), 100u)
{
	m_stage.setFillColor(sf::Color(0, 51, 102));
	m_stage.setOutlineThickness(2.f);
	m_stage.setOutlineColor(sf::Color::Black);
	m_timer.setFillColor(sf::Color(0, 51, 102));
	m_timer.setOutlineThickness(2.f);
	m_timer.setOutlineColor(sf::Color::Black);
	m_score.setFillColor(sf::Color(0, 51, 102));
	m_score.setOutlineThickness(2.f);
	m_score.setOutlineColor(sf::Color::Black);
	m_enemies.setFillColor(sf::Color(0, 51, 102));
	m_powerUps.setFillColor(sf::Color(0, 51, 102));
}


////////////////////////////////////////////////////////////
GameBoard::GameBoard(sf::RenderWindow& window) try
	: Executable(window)
	, m_timerIcon(ResourceManager::getResource().getTexture(SPRITE_SHEET), { 0,446,50,52 })
{
	loadLevel();
	m_window.setView(m_window.getDefaultView());
	m_window.setMouseCursorVisible(false);

	m_centerOfView = sf::Vector2f(m_window.getSize() / 2u);

	for (auto& life : m_robotLivesSprite) {
		life.setTexture(ResourceManager::getResource().getTexture(SPRITE_SHEET));
		life.setTextureRect({ 50,446, 45,50 });
		life.setScale(1.5f, 1.5);
	}

	for (size_t i = 0; i < m_powerUpsSprites.size(); ++i) {
		m_powerUpsSprites[i].first.setTexture(ResourceManager::getResource().getTexture(SPRITE_SHEET));
		m_powerUpsSprites[i].first.setScale(3.f, 3.f);
		m_powerUpsSprites[i].first.setTextureRect({ static_cast<int>(i) * 48 + 24,330,24,24 });
		m_powerUpsSprites[i].second.setTexture(ResourceManager::getResource().getTexture(SPRITE_SHEET));
		m_powerUpsSprites[i].second.setScale(3.f, 3.f);
		m_powerUpsSprites[i].second.setTextureRect({ static_cast<int>(i) * 48,330,24,24 });
	}
	m_timerIcon.setScale(1.5f, 1.5f);

} catch (...) {
	throw;
}


////////////////////////////////////////////////////////////

void GameBoard::run()
{
	auto& resources = ResourceManager::getResource();
	resources.playSound("music");
	while (m_window.isOpen()) {
		auto wait = m_timePerFrame - m_deltaTime - m_clock.getElapsedTime();
		if (wait > sf::Time::Zero) sf::sleep(wait);
		m_deltaTime += std::min(m_clock.restart(), sf::milliseconds(200));
		while (m_deltaTime >= m_timePerFrame) {
			m_deltaTime -= m_timePerFrame;
			const bool paused = game.state().paused;
			if (!processGameEvents()) return;
			if (game.state().paused) {
				if (!paused) display();
				continue;
			}
			auto outcome = game.step(input);
			input.bomb = false;
			if (outcome == Outcome::Lost || outcome == Outcome::Won) {
				endGame(outcome == Outcome::Won ? "YOU WON!" : "GAME - OVER");
				return;
			}
			if (outcome != Outcome::Playing) loadLevel();
			if (game.state().collected) resources.playSound("coin");
			if (game.state().detonated) resources.playSound("explosion");
			setCenter();
			display();
		}
	}
}

void GameBoard::showStageEntry()
{
	m_window.clear();
	m_view.setViewport({ 0.f,0.f,1.f,1.f });
	m_window.setView(m_view);
	m_info.m_level.setString("STAGE " + std::to_string(game.state().stage));
	m_info.m_level.setPosition(m_window.getView().getCenter() - sf::Vector2f(static_cast<float>(m_info.m_level.getString().getSize()) * 35, 100.f));
	m_window.draw(m_info.m_level);
	m_window.display();
	sf::sleep(sf::seconds(2.f));
}


////////////////////////////////////////////////////////////
void GameBoard::loadLevel()
{
	input = {};
	showStageEntry();
	m_window.setView(m_window.getDefaultView());
	m_rightExtremeCorner = sf::Vector2f(game.grid().width()*Grid::side, game.grid().height()*Grid::side);

	m_centerOfView = sf::Vector2f(m_window.getSize() / 2u);
	m_centerOfView.y += 13.f * SCALE;

	setCenter();
	// The stage title is a blocking screen, not two seconds of simulation.
	m_sampleClock.restart();
	m_frames = 0;
	m_deltaTime = sf::Time::Zero;
	m_clock.restart();
}


////////////////////////////////////////////////////////////

bool GameBoard::processGameEvents()
{
	sf::Event e;
	while (m_window.pollEvent(e)) {
		if (e.type == sf::Event::Closed) { m_window.close(); return false; }
		if (e.type == sf::Event::LostFocus) input = {};
		bool down = e.type == sf::Event::KeyPressed;
		if (!down && e.type != sf::Event::KeyReleased) continue;
		const auto key = e.key.code;
		if (key == sf::Keyboard::Escape && down) return false;
		if (!down && (key == sf::Keyboard::F3 || key == sf::Keyboard::D)) {
			m_debug = !m_debug;
			if (game.state().paused) display();
		}
		if (!down && key == sf::Keyboard::Space) {
			input = {};
			game.pause(!game.state().paused);
			auto& resources = ResourceManager::getResource();
			if (game.state().paused) resources.pauseSound("music");
			else resources.playSound("music");
		}
		if (game.state().paused) continue;
		if (down && key == sf::Keyboard::X) input.bomb = true;
		for (auto [button, direction] : {std::pair{sf::Keyboard::Up, UP},
			{sf::Keyboard::Down, DOWN}, {sf::Keyboard::Left, LEFT}, {sf::Keyboard::Right, RIGHT}}) {
			if (button == key && (down || input.direction == direction))
				input.direction = down ? direction : STAND;
		}
	}
	return true;
}

void GameBoard::display()
{

	m_window.clear(sf::Color(204, 204, 153));

	sf::RectangleShape background(m_window.getView().getSize());
	background.setPosition(m_window.getView().getCenter() - background.getSize() / 2.f);
	background.setFillColor(sf::Color(51, 131, 52));
	m_window.draw(background);

	drawStaticObjects();
	displayMiniMap();
	displayHeader();
	displaySideBar();

	m_view.setViewport(sf::FloatRect(0.f, 0.087f, 0.75f, 1.f - 0.085f));
	m_window.setView(m_view);

	if (game.state().paused) {
		m_info.m_level.setString("PAUSE");
		m_info.m_level.setPosition(m_window.getView().getCenter() - sf::Vector2f(static_cast<float>(m_info.m_level.getString().getSize()) * 35, 100.f));
		m_window.draw(m_info.m_level);
	}

	if (m_debug && !game.blasts().cells.empty()) drawDebug();
	m_window.display();
	++m_frames;
	if (m_sampleClock.getElapsedTime().asSeconds() >= 0.5f) {
		m_fps = m_frames / m_sampleClock.restart().asSeconds();
		m_frames = 0;
	}
}

////////////////////////////////////////////////////////////
void GameBoard::drawStaticObjects()
{
	Renderer renderer(m_window, game.state().ticks);
	for (const auto& tile : game.grid()) renderer.draw(tile);
	for (const auto& enemy : game.enemies()) renderer.draw(*enemy);
	renderer.draw(game.player(), input.direction);
	if (game.player().protectedNow()) {
		sf::CircleShape shield(30.f, 40);
		shield.setPosition(game.player().collisionCenter() - sf::Vector2f(30.f,30.f));
		shield.setFillColor({ 72, 221, 255, 55 });
		shield.setOutlineColor({ 170, 248, 255 });
		shield.setOutlineThickness(3.f);
		m_window.draw(shield);
	}
}


////////////////////////////////////////////////////////////
void GameBoard::setCenter()
{
	auto windowSize = m_window.getView().getSize();

	if (game.player().getPosition().x > windowSize.x / 2.f)
		m_centerOfView.x = m_rightExtremeCorner.x - game.player().getPosition().x < windowSize.x / 2.f ?
		m_rightExtremeCorner.x - windowSize.x / 2.f : game.player().getPosition().x;

	if (game.player().getPosition().y > windowSize.y / 2.f)
		m_centerOfView.y = m_rightExtremeCorner.y - game.player().getPosition().y < windowSize.y / 2.f ?
		m_rightExtremeCorner.y - windowSize.y / 2.f : game.player().getPosition().y;

	m_view.setCenter(m_centerOfView);
	m_view.setSize(windowSize);
}


////////////////////////////////////////////////////////////
void GameBoard::displayHeader()
{
	sf::View header({ 0.f,0.f }, m_window.getView().getSize());
	header.setViewport(sf::FloatRect(0.f, 0.f, 1.f, 1.f));
	m_window.setView(header);

	m_info.m_stage.setString("STAGE - " + std::to_string(game.state().stage));
	m_info.m_stage.setPosition(m_window.getView().getCenter() - m_window.getView().getSize() / 2.f + sf::Vector2f(50.f, 0.f));
	auto s = game.state().secondsLeft() % 60;
	auto seconds = s < 10 ? '0' + std::to_string(s) : std::to_string(s);
	auto minuts = std::to_string(game.state().secondsLeft() / 60);
	m_timerIcon.setPosition(m_window.getView().getCenter() - sf::Vector2f(230.f, m_window.getView().getSize().y / 2.f - 20.f));
	m_info.m_timer.setString(minuts + ':' + seconds);
	m_info.m_timer.setPosition(m_timerIcon.getPosition() + sf::Vector2f(100.f, -20.f));
	m_info.m_score.setString("SCORE : " + std::to_string(game.state().score));
	m_info.m_score.setPosition(m_info.m_timer.getPosition() + sf::Vector2f(500.f, 0.f));

	m_window.draw(m_info.m_stage);
	m_window.draw(m_timerIcon);
	m_window.draw(m_info.m_timer);
	m_window.draw(m_info.m_score);
}


////////////////////////////////////////////////////////////
void GameBoard::displaySideBar()
{
	for (size_t i = 0; i < game.state().lives; ++i) {
		m_robotLivesSprite[i].setPosition(-30 + m_window.getView().getSize().x / 3 + i * 70, -200.f);
		m_window.draw(m_robotLivesSprite[i]);
	}
	m_info.m_enemies.setString("REMAINING ENEMIES - " + std::to_string(game.enemies().size()));
	m_info.m_enemies.setPosition(10 + m_window.getView().getSize().x / 4, -100.f);

	m_info.m_powerUps.setString("POWERUPS :");
	m_info.m_powerUps.setPosition(-20 + m_window.getView().getSize().x / 3, -40.f);

	m_window.draw(m_info.m_enemies);
	m_window.draw(m_info.m_powerUps);

	for (size_t i = 0; i < m_powerUpsSprites.size(); ++i) {
		m_powerUpsSprites[i].first.setPosition(60 + m_window.getView().getSize().x / 3, static_cast<float>(i) * 96 + 20);
		m_powerUpsSprites[i].second.setPosition(60 + m_window.getView().getSize().x / 3, static_cast<float>(i) * 96 + 20);
		m_window.draw(game.state().upgrades[i] ? m_powerUpsSprites[i].second : m_powerUpsSprites[i].first);
	}
}


////////////////////////////////////////////////////////////
void GameBoard::displayMiniMap()
{
	sf::View miniMap(
		(m_rightExtremeCorner - m_leftExtremeCorner) / 2.f + m_leftExtremeCorner
		, (m_rightExtremeCorner - m_leftExtremeCorner));
	miniMap.setViewport(sf::FloatRect(0.75f, 0.087f, 0.25f, 0.25f));
	m_window.setView(miniMap);
	sf::RectangleShape background(m_window.getView().getSize());
	background.setPosition(m_window.getView().getCenter() - background.getSize() / 2.f);
	background.setFillColor(sf::Color::Black);
	m_window.draw(background);
	drawStaticObjects();
}


////////////////////////////////////////////////////////////
void GameBoard::endGame(const std::string& msg)
{
	ResourceManager::getResource().stopSound("music");
	m_window.clear();
	m_view.setViewport({ 0.f,0.f,1.f,1.f });
	m_window.setView(m_view);
	m_info.m_level.setString(msg);
	m_info.m_level.setPosition(m_window.getView().getCenter() - sf::Vector2f(static_cast<float>(m_info.m_level.getString().getSize()) * 35, 0.f));
	m_window.draw(m_info.m_level);
	m_window.display();
	sf::sleep(sf::seconds(2.f));
	Score score(game.state().score);
	score.run();
}


////////////////////////////////////////////////////////////
void GameBoard::drawDebug()
{
	auto center = [&](int i) {
		auto r = game.grid().at(i).getRect();
		return sf::Vector2f(r.left + r.width/2, r.top + r.height/2);
	};
	auto box = [&](sf::FloatRect r, sf::Color color) {
		sf::RectangleShape rect({ r.width, r.height });
		rect.setPosition(r.left, r.top);
		rect.setFillColor(sf::Color::Transparent);
		rect.setOutlineColor(color);
		rect.setOutlineThickness(-2);
		m_window.draw(rect);
	};
	const sf::Color cyan(89, 244, 255), gold(255, 219, 98);
	int bombs = 0, visited = 0;
	sf::RectangleShape marker;
	for (int i = 0; i < int(game.blasts().cells.size()); ++i) {
		const auto& c = game.blasts().cells[i];
		const auto& tile = game.grid().at(i);
		if (c.kind == BlastMap::Kind::Bomb) ++bombs;
		if (auto obj = tile.getObject()) box(obj->getGlobalBounds(), { 255, 255, 255, 90 });
		if (i < int(game.routes().chase.distance.size()) && game.routes().chase.distance[i] >= 0) {
			++visited;
			marker.setSize({ 5, 5 });
			marker.setPosition(center(i) - sf::Vector2f(2.5f, 2.5f));
			marker.setFillColor(cyan);
			m_window.draw(marker);
		}
		if (c.ticks < BlastMap::safe()) {
			marker.setSize({ 56, 56 });
			marker.setPosition(center(i) - sf::Vector2f(28, 28));
			marker.setFillColor(c.ticks <= 30 ? sf::Color(255, 66, 52, 145) : sf::Color(255, 170, 37, 108));
			m_window.draw(marker);
		}
	}
	box(game.player().getGlobalBounds(), cyan);
	for (const auto& enemy : game.enemies()) {
		box(enemy->getGlobalBounds(), gold);
		int i = game.grid().index(enemy->collisionCenter());
		if (i < 0 || i >= int(game.routes().chase.next.size())) continue;
		const auto& ai = enemy->navigation;
		if (ai.behavior == Behavior::Wander) continue;
		const auto& route = ai.route(game.routes(), game.blasts(), i);
		const int target = ai.destination;
		sf::VertexArray path(sf::LineStrip);
		path.append({ enemy->collisionCenter(), cyan });
		if (target >= 0) path.append({ center(target), cyan });
		if (target >= 0 && (ai.behavior != Behavior::Evade || Navigation::urgent(game.blasts().cells[i]))) {
			for (int j = route.next[target]; j >= 0; j = route.next[j])
				path.append({ center(j), cyan });
		}
		m_window.draw(path);
		if (target >= 0) {
			auto p = center(target);
			box({ p.x - 8, p.y - 8, 16, 16 }, gold);
		}
	}
	m_window.setView(m_window.getDefaultView());
	std::string stats = "F3 / D    " + std::to_string(int(m_fps + .5f)) + " FPS    " +
		std::to_string(int(1000.f / std::max(1.f,m_fps))) + " ms    " +
		std::to_string(game.enemies().size()) + " enemies    " + std::to_string(bombs) +
		" bombs    " + std::to_string(visited) + " reachable";
	sf::Text text(stats + "\nCyan   BFS routes     Gold   next step     Orange / red   blast forecast",
		ResourceManager::getResource().getSideBarFont(), 20);
	auto y = m_window.getDefaultView().getSize().y - 80.f;
	sf::RectangleShape panel({ text.getLocalBounds().width + 38.f, 66.f });
	panel.setPosition(12, y);
	panel.setFillColor({ 10, 22, 34, 236 });
	m_window.draw(panel);
	text.setPosition(30, y + 6);
	m_window.draw(text);
	m_window.setView(m_view);
}
