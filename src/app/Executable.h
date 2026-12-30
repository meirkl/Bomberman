#pragma once
#include "app/Buttons.h"
#include "infrastructure/ResourceManager.h"
#include <functional>

#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

/// \brief The buttons executables
class Executable {
  public:
    ////////////////////////////////////////////////////////////
    /// \brief Constructor
    ///
    /// Sets the window
    ///
    ////////////////////////////////////////////////////////////
    explicit Executable(sf::RenderWindow& window, ResourceManager& assets);

    ////////////////////////////////////////////////////////////
    /// \brief Destructor
    ///
    ////////////////////////////////////////////////////////////
    virtual ~Executable() = default;

    virtual void run() = 0;

    ////////////////////////////////////////////////////////////
    /// \brief Keeps the window open to display information
    ///
    ////////////////////////////////////////////////////////////
    void showUntilBack(const std::function<void(sf::Vector2f)>& draw,
                       const std::function<bool(const sf::Event&)>& handle = {});

  protected:
    ResourceManager& resources;
    sf::RenderWindow& m_window; ///< Display window
    sf::FloatRect backBounds() const;
    void drawBack();
};

class HighScore : public Executable {
  public:
    using Executable::Executable;

    void run() override;
};

class Instructions : public Executable {
  public:
    using Executable::Executable;
    void run() override;
};
