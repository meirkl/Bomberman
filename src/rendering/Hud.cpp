#include "rendering/Hud.h"
#include "infrastructure/ResourceManager.h"
#include <format>
GameInfo::GameInfo()
    : m_stage("", ResourceManager::getResource().getGameFont(), 80u),
      m_timer("", ResourceManager::getResource().getGameFont(), 80u),
      m_score("", ResourceManager::getResource().getGameFont(), 80u),
      m_enemies("", ResourceManager::getResource().getSideBarFont(), 40u),
      m_powerUps("", ResourceManager::getResource().getSideBarFont(), 40u),
      m_level("", ResourceManager::getResource().getGameFont(), 100u) {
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

Hud::Hud() : m_timerIcon(ResourceManager::getResource().getTexture(SPRITE_SHEET), {0, 446, 50, 52}) {
    for (auto& life : m_robotLivesSprite) {
        life.setTexture(ResourceManager::getResource().getTexture(SPRITE_SHEET));
        life.setTextureRect({50, 446, 45, 50});
        life.setScale(1.5f, 1.5);
    }

    for (size_t i = 0; i < m_powerUpsSprites.size(); ++i) {
        m_powerUpsSprites[i].first.setTexture(ResourceManager::getResource().getTexture(SPRITE_SHEET));
        m_powerUpsSprites[i].first.setScale(3.f, 3.f);
        m_powerUpsSprites[i].first.setTextureRect({static_cast<int>(i) * 48 + 24, 330, 24, 24});
        m_powerUpsSprites[i].second.setTexture(ResourceManager::getResource().getTexture(SPRITE_SHEET));
        m_powerUpsSprites[i].second.setScale(3.f, 3.f);
        m_powerUpsSprites[i].second.setTextureRect({static_cast<int>(i) * 48, 330, 24, 24});
    }
    m_timerIcon.setScale(1.5f, 1.5f);
}
void Hud::draw(sf::RenderWindow& m_window, const Simulation& game) {
    sf::View header({0.f, 0.f}, m_window.getView().getSize());
    header.setViewport(sf::FloatRect(0.f, 0.f, 1.f, 1.f));
    m_window.setView(header);

    m_info.m_stage.setString("STAGE - " + std::to_string(game.state().stage));
    m_info.m_stage.setPosition(m_window.getView().getCenter() - m_window.getView().getSize() / 2.f +
                               sf::Vector2f(50.f, 0.f));
    auto seconds = game.state().secondsLeft();
    m_timerIcon.setPosition(m_window.getView().getCenter() -
                            sf::Vector2f(230.f, m_window.getView().getSize().y / 2.f - 20.f));
    m_info.m_timer.setString(std::format("{}:{:02}", seconds / 60, seconds % 60));
    m_info.m_timer.setPosition(m_timerIcon.getPosition() + sf::Vector2f(100.f, -20.f));
    m_info.m_score.setString("SCORE : " + std::to_string(game.state().score));
    m_info.m_score.setPosition(m_info.m_timer.getPosition() + sf::Vector2f(500.f, 0.f));

    m_window.draw(m_info.m_stage);
    m_window.draw(m_timerIcon);
    m_window.draw(m_info.m_timer);
    m_window.draw(m_info.m_score);
    sidebar(m_window, game);
}

void Hud::sidebar(sf::RenderWindow& m_window, const Simulation& game) {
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
        m_powerUpsSprites[i].first.setPosition(60 + m_window.getView().getSize().x / 3,
                                               static_cast<float>(i) * 96 + 20);
        m_powerUpsSprites[i].second.setPosition(60 + m_window.getView().getSize().x / 3,
                                                static_cast<float>(i) * 96 + 20);
        m_window.draw(game.state().upgrades[i] ? m_powerUpsSprites[i].second
                                               : m_powerUpsSprites[i].first);
    }
}
