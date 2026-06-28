//
// Created by alexl on 11/06/2026.
//

#ifndef RENDER_HPP
#define RENDER_HPP

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/System/Clock.hpp>
#include <deque>
#include <optional>
#include <string>
#include <vector>
#include "../controller/PlayerController.hpp"
#include "World.hpp"

class Renderer
{
public:
    enum class EffectType
    {
        ResourceGain,
        ResourceDrop,
        IncantationActive,
        IncantationResult,
        Broadcast
    };

    struct Effect
    {
        EffectType type;
        int x = 0;
        int y = 0;
        int playerId = -1;
        int resource = -1;
        bool success = false;
        sf::Time start;
        sf::Time duration = sf::seconds(0);
        std::string text;
    };

    Renderer(sf::RenderWindow &window, const World &world,
             const PlayerController &players);

    void render();
    void addDebugLine(const std::string &line);
    void setConnected(bool connected) { _connected = connected; }
    void selectPlayer(int playerID) { _selectedPlayerId = playerID; }
    void handleClick(const sf::RenderWindow &window, const sf::Vector2i &mousePos, const sf::View &view);
    void clearSelectedPlayer();

    void addResourceEffect(int playerId, int resource, bool gained);
    void addBroadcastEffect(int playerId, const std::string &message);
    void addIncantationStart(int x, int y);
    void addIncantationResult(int x, int y, bool success);
    void toggleDebugPanel();
    const sf::Font &getFont() const { return _font; }

private:
    void computeLayout();
    void renderMap();
    void renderResources();
    void renderPlayers();
    void renderEffects();
    void renderHUD();
    void renderDebugButton();
    void renderDebugPanel();
    void renderPlayerCharacter(float px, float py, const Player &player);
    void renderPlayerPanel();

    sf::RenderWindow &_window;
    const World &_world;
    const PlayerController &_players;
    float _tileSize = 0.f;
    float _offsetX = 0.f;
    float _offsetY = 0.f;
    bool _connected = true;
    bool _showDebugPanel = false;

    sf::Font _font;
    sf::Texture _grassTexture;
    sf::Texture _foodTexture;
    sf::Texture _linemateTexture;
    sf::Texture _deraumereTexture;
    sf::Texture _siburTexture;
    sf::Texture _mendianeTexture;
    sf::Texture _phirasTexture;
    sf::Texture _thystameTexture;
    sf::Texture _playerTexture;
    int _playerSpriteFrames = 1;
    sf::Clock _playerAnimationClock;
    std::deque<std::string> _debugLines;
    std::vector<Effect> _effects;
    sf::Clock _effectClock;
    std::optional<int> _selectedPlayerId;
    static const int MAX_DEBUG_LINES = 20;
    sf::Texture _jfkTexture;
    sf::Texture _jeeTexture;
};

#endif // RENDER_HPP