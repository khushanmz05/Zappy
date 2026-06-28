#include "../../include/render/Render.hpp"

#include <algorithm>
#include <cmath>
#include <string>

namespace
{
    const float WIN_W = 1280.f;
    const float WIN_H = 720.f;
    const float PADDING = 40.f;
    const sf::Color RESOURCE_COLORS[7] = {
        sf::Color(255, 200, 60),
        sf::Color(160, 210, 255),
        sf::Color(100, 220, 120),
        sf::Color(210, 120, 255),
        sf::Color(255, 140, 80),
        sf::Color(80, 200, 220),
        sf::Color(255, 80, 80)};
}

Renderer::Renderer(sf::RenderWindow &window, const World &world, const PlayerController &players)
    : _window(window), _world(world), _players(players)
{
    if (!_font.loadFromFile("gui/assets/font.ttf"))
        throw std::runtime_error("Cannot load font");
    if (!_grassTexture.loadFromFile("gui/assets/grass18.png"))
        throw std::runtime_error("Cannot load grass texture");
    if (!_foodTexture.loadFromFile("gui/assets/sirloin1.png"))
        throw std::runtime_error("Cannot load food texture");
    if (!_linemateTexture.loadFromFile("gui/assets/ironore.png"))
        throw std::runtime_error("Cannot load linemate texture");
    if (!_deraumereTexture.loadFromFile("gui/assets/crystal.png"))
        throw std::runtime_error("Cannot load deraumere texture");
    if (!_siburTexture.loadFromFile("gui/assets/copperore.png"))
        throw std::runtime_error("Cannot load sibur texture");
    if (!_mendianeTexture.loadFromFile("gui/assets/gem.png"))
        throw std::runtime_error("Cannot load mendiane texture");
    if (!_phirasTexture.loadFromFile("gui/assets/crystal-red.png"))
        throw std::runtime_error("Cannot load phiras texture");
    if (!_thystameTexture.loadFromFile("gui/assets/crystal-purple.png"))
        throw std::runtime_error("Cannot load thystame texture");
    if (!_playerTexture.loadFromFile("gui/assets/kmd.png"))
        throw std::runtime_error("Cannot load player sprite texture");
    if (!_jfkTexture.loadFromFile("gui/assets/jfk.png"))
        throw std::runtime_error("Cannot load jfk texture");
    if (!_jeeTexture.loadFromFile("gui/assets/jee.png"))
        throw std::runtime_error("Cannot load jee texture");

    _jfkTexture.setSmooth(true);
    _jeeTexture.setSmooth(true);
    _playerTexture.setSmooth(true);
    _playerSpriteFrames = 1;

    _grassTexture.setRepeated(true);
    computeLayout();
}

void Renderer::addDebugLine(const std::string &line)
{
    _debugLines.push_back(line);
    if (static_cast<int>(_debugLines.size()) > MAX_DEBUG_LINES)
        _debugLines.pop_front();
}

void Renderer::computeLayout()
{
    if (!_world.isInitialized() || _world.getWidth() <= 0 || _world.getHeight() <= 0)
    {
        _tileSize = 0.f;
        _offsetX = 0.f;
        _offsetY = 0.f;
        return;
    }

    const float availW = WIN_W - PADDING * 2.f;
    const float availH = WIN_H - PADDING * 2.f;
    _tileSize = std::min(availW / static_cast<float>(_world.getWidth()), availH / static_cast<float>(_world.getHeight()));
    _offsetX = (WIN_W - _tileSize * static_cast<float>(_world.getWidth())) / 2.f;
    _offsetY = (WIN_H - _tileSize * static_cast<float>(_world.getHeight())) / 2.f;
}

void Renderer::render()
{
    computeLayout();
    _window.clear(sf::Color(20, 25, 40));
    renderMap();
    renderResources();
    renderPlayers();
    renderEffects();
    if (_showDebugPanel)
        renderHUD();
    renderDebugButton();
    renderPlayerPanel();
}

void Renderer::renderDebugPanel()
{
    sf::RectangleShape panel(sf::Vector2f(300.f, 720.f));
    panel.setFillColor(sf::Color(0, 0, 0, 200));
    panel.setPosition(980.f, 0.f);
    _window.draw(panel);

    sf::Text text;
    text.setFont(_font);
    text.setCharacterSize(12);
    text.setFillColor(sf::Color(180, 255, 180));

    std::string header = "=== DEBUG ===\n";
    header += std::string(_connected ? "Connected: yes" : "Status: DISCONNECTED") + "\n";
    header += "Map: " + std::to_string(_world.getWidth()) + "x" + std::to_string(_world.getHeight()) + "\n";
    header += "Players: " + std::to_string(_players.getPlayers().size()) + "\n";
    header += "-------------\n";

    text.setString(header);
    text.setPosition(985.f, 5.f);
    _window.draw(text);

    sf::Text lineText;
    lineText.setFont(_font);
    lineText.setCharacterSize(11);
    lineText.setFillColor(sf::Color(150, 220, 255));

    float y = 90.f;
    for (const std::string &line : _debugLines)
    {
        std::string display = line.size() > 35 ? line.substr(0, 35) + "..." : line;
        lineText.setString(display);
        lineText.setPosition(985.f, y);
        _window.draw(lineText);
        y += 15.f;
    }
}

void Renderer::renderHUD()
{
    sf::RectangleShape hud(sf::Vector2f(260.f, 78.f));
    hud.setFillColor(sf::Color(10, 10, 15, 210));
    hud.setOutlineThickness(1.f);
    hud.setOutlineColor(sf::Color(120, 120, 140, 180));
    hud.setPosition(10.f, 10.f);
    _window.draw(hud);

    sf::Text hudText;
    hudText.setFont(_font);
    hudText.setCharacterSize(14);
    hudText.setFillColor(sf::Color(220, 220, 255));

    std::string status = _connected ? "Connected" : "Disconnected";
    std::string body = "Status: " + status + "\n";
    body += "Map: " + std::to_string(_world.getWidth()) + "x" + std::to_string(_world.getHeight()) + "\n";
    body += "Players: " + std::to_string(_players.getPlayers().size()) + "\n";
    body += "Debug: ON [TAB]";

    hudText.setString(body);
    hudText.setPosition(18.f, 16.f);
    _window.draw(hudText);
}

void Renderer::renderDebugButton()
{
    sf::RectangleShape button(sf::Vector2f(180.f, 26.f));
    button.setFillColor(sf::Color(60, 60, 80, 220));
    button.setPosition(1080.f, 10.f);
    _window.draw(button);

    sf::Text buttonText;
    buttonText.setFont(_font);
    buttonText.setCharacterSize(13);
    buttonText.setFillColor(sf::Color(230, 230, 250));
    buttonText.setString(_showDebugPanel ? "Hide Debug [TAB]" : "Show Debug [TAB]");
    buttonText.setPosition(1090.f, 14.f);
    _window.draw(buttonText);
}

void Renderer::renderMap()
{
    sf::Sprite tile;
    tile.setTexture(_grassTexture);

    sf::RectangleShape glow(sf::Vector2f(_tileSize - 1.f, _tileSize - 1.f));
    glow.setFillColor(sf::Color(0, 0, 0, 0));
    glow.setOutlineThickness(3.f);
    glow.setOutlineColor(sf::Color(255, 220, 50, 200));

    for (int y = 0; y < _world.getHeight(); ++y)
    {
        for (int x = 0; x < _world.getWidth(); ++x)
        {
            float px = _offsetX + static_cast<float>(x) * _tileSize;
            float py = _offsetY + static_cast<float>(y) * _tileSize;

            tile.setTextureRect(sf::IntRect(0, 0, static_cast<int>(_tileSize), static_cast<int>(_tileSize)));
            tile.setPosition(px, py);
            _window.draw(tile);

            sf::RectangleShape border(sf::Vector2f(_tileSize - 1.f, _tileSize - 1.f));
            border.setFillColor(sf::Color(0, 0, 0, 0));
            border.setOutlineThickness(1.f);
            border.setOutlineColor(sf::Color(0, 0, 0, 80));
            border.setPosition(px, py);
            _window.draw(border);

            if (_world.isIncanting(x, y))
            {
                glow.setPosition(px, py);
                _window.draw(glow);
            }
        }
    }
}

void Renderer::renderResources()
{
    const sf::Texture *textures[7] = {
        &_foodTexture,
        &_linemateTexture,
        &_deraumereTexture,
        &_siburTexture,
        &_mendianeTexture,
        &_phirasTexture,
        &_thystameTexture};

    for (int y = 0; y < _world.getHeight(); ++y)
    {
        for (int x = 0; x < _world.getWidth(); ++x)
        {
            const Tile &tile = _world.getTile(x, y);
            float px = _offsetX + static_cast<float>(x) * _tileSize;
            float py = _offsetY + static_cast<float>(y) * _tileSize;

            float iconSize = std::max(8.f, _tileSize * 0.22f);
            float gap = std::max(2.f, _tileSize * 0.04f);

            int visibleIndex = 0;
            for (int r = 0; r < 7; ++r)
            {
                if (tile.resources[r] <= 0)
                    continue;

                sf::Sprite sprite;
                sprite.setTexture(*textures[r]);

                auto bounds = sprite.getLocalBounds();
                sprite.setScale(iconSize / bounds.width, iconSize / bounds.height);

                int row = visibleIndex / 3;
                int col = visibleIndex % 3;

                float sx = px + 3.f + col * (iconSize + gap);
                float sy = py + 3.f + row * (iconSize + gap);

                sprite.setPosition(sx, sy);
                _window.draw(sprite);
                ++visibleIndex;
            }
        }
    }
}

void Renderer::renderPlayers()
{
    for (const std::pair<const int, Player> &entry : _players.getPlayers())
    {
        const Player &player = entry.second;
        const float px = _offsetX + static_cast<float>(player.x) * _tileSize;
        const float py = _offsetY + static_cast<float>(player.y) * _tileSize;
        renderPlayerCharacter(px, py, player);
    }
}

void Renderer::renderEffects()
{
    const sf::Time now = _effectClock.getElapsedTime();
    std::vector<Effect> activeEffects;
    activeEffects.reserve(_effects.size());

    for (const Effect &effect : _effects)
    {
        const sf::Time elapsed = now - effect.start;
        if (elapsed < effect.duration)
        {
            activeEffects.push_back(effect);
            const float progress = elapsed.asSeconds() / effect.duration.asSeconds();

            if (effect.type == EffectType::ResourceGain || effect.type == EffectType::ResourceDrop)
            {
                auto it = _players.getPlayers().find(effect.playerId);
                if (it == _players.getPlayers().end())
                    continue;
                const Player &player = it->second;
                const float px = _offsetX + static_cast<float>(player.x) * _tileSize;
                const float py = _offsetY + static_cast<float>(player.y) * _tileSize;
                const float radius = std::max(6.f, _tileSize * 0.2f);

                sf::CircleShape pulse(radius + progress * 8.f);
                pulse.setFillColor(sf::Color(255, 255, 255, static_cast<sf::Uint8>(180 * (1.f - progress))));
                pulse.setPosition(px + _tileSize / 2.f - pulse.getRadius(), py + _tileSize / 2.f - pulse.getRadius());
                _window.draw(pulse);

                sf::Text text;
                text.setFont(_font);
                text.setCharacterSize(14);
                text.setFillColor(effect.type == EffectType::ResourceGain ? sf::Color(140, 255, 140) : sf::Color(255, 140, 140));
                text.setString(effect.type == EffectType::ResourceGain ? "+1" : "-1");
                text.setPosition(px + _tileSize / 2.f - 10.f, py + _tileSize / 2.f - 10.f - progress * 20.f);
                _window.draw(text);
            }
            else if (effect.type == EffectType::Broadcast)
            {
                auto it = _players.getPlayers().find(effect.playerId);
                if (it == _players.getPlayers().end())
                    continue;
                const Player &player = it->second;
                const float px = _offsetX + static_cast<float>(player.x) * _tileSize;
                const float py = _offsetY + static_cast<float>(player.y) * _tileSize;

                sf::CircleShape halo(_tileSize * 0.4f + progress * 4.f);
                halo.setFillColor(sf::Color(255, 255, 100, static_cast<sf::Uint8>(120 * (1.f - progress))));
                halo.setOutlineThickness(2.f);
                halo.setOutlineColor(sf::Color(255, 255, 150, static_cast<sf::Uint8>(200 * (1.f - progress))));
                halo.setPosition(px + _tileSize / 2.f - halo.getRadius(), py + _tileSize / 2.f - halo.getRadius());
                _window.draw(halo);

                sf::Text text;
                text.setFont(_font);
                text.setCharacterSize(12);
                text.setFillColor(sf::Color(255, 255, 200, static_cast<sf::Uint8>(220 * (1.f - progress))));
                text.setString(effect.text);
                text.setPosition(px, py - 20.f - progress * 10.f);
                _window.draw(text);
            }
            else if (effect.type == EffectType::IncantationActive || effect.type == EffectType::IncantationResult)
            {
                const float px = _offsetX + static_cast<float>(effect.x) * _tileSize;
                const float py = _offsetY + static_cast<float>(effect.y) * _tileSize;
                const float size = _tileSize * 0.8f;
                sf::RectangleShape pulse(sf::Vector2f(size, size));
                pulse.setPosition(px + (_tileSize - size) / 2.f, py + (_tileSize - size) / 2.f);
                if (effect.type == EffectType::IncantationActive)
                {
                    pulse.setFillColor(sf::Color(180, 100, 255, static_cast<sf::Uint8>(100 + 120 * (0.5f + 0.5f * std::sin(progress * 6.28f)))));
                }
                else
                {
                    pulse.setFillColor(effect.success ? sf::Color(120, 255, 120, 140) : sf::Color(255, 120, 120, 140));
                    sf::RectangleShape border(sf::Vector2f(size + 6.f, size + 6.f));
                    border.setPosition(px + (_tileSize - size) / 2.f - 3.f, py + (_tileSize - size) / 2.f - 3.f);
                    border.setFillColor(sf::Color::Transparent);
                    border.setOutlineThickness(3.f);
                    border.setOutlineColor(effect.success ? sf::Color(80, 220, 100, 200) : sf::Color(255, 80, 80, 200));
                    _window.draw(border);

                    sf::Text text;
                    text.setFont(_font);
                    text.setCharacterSize(14);
                    text.setFillColor(sf::Color::White);
                    text.setString(effect.success ? "INCANT SUCCESS" : "INCANT FAIL");
                    text.setPosition(px + 8.f, py + _tileSize - 24.f);
                    _window.draw(text);
                }
                _window.draw(pulse);
            }
        }
    }

    _effects.swap(activeEffects);
}

void Renderer::addResourceEffect(int playerId, int resource, bool gained)
{
    Effect effect;
    effect.type = gained ? EffectType::ResourceGain : EffectType::ResourceDrop;
    effect.playerId = playerId;
    effect.resource = resource;
    effect.start = _effectClock.getElapsedTime();
    effect.duration = sf::seconds(1.0f);
    _effects.push_back(effect);
}

void Renderer::addBroadcastEffect(int playerId, const std::string &message)
{
    Effect effect;
    effect.type = EffectType::Broadcast;
    effect.playerId = playerId;
    effect.start = _effectClock.getElapsedTime();
    effect.duration = sf::seconds(2.0f);
    effect.text = message;
    _effects.push_back(effect);
}

void Renderer::addIncantationStart(int x, int y)
{
    Effect effect;
    effect.type = EffectType::IncantationActive;
    effect.x = x;
    effect.y = y;
    effect.start = _effectClock.getElapsedTime();
    effect.duration = sf::seconds(30.0f);
    _effects.push_back(effect);
}

void Renderer::addIncantationResult(int x, int y, bool success)
{
    _effects.erase(std::remove_if(_effects.begin(), _effects.end(), [x, y](const Effect &effect)
                                  { return effect.type == EffectType::IncantationActive && effect.x == x && effect.y == y; }),
                   _effects.end());

    Effect effect;
    effect.type = EffectType::IncantationResult;
    effect.x = x;
    effect.y = y;
    effect.success = success;
    effect.start = _effectClock.getElapsedTime();
    effect.duration = sf::seconds(2.0f);
    _effects.push_back(effect);
}

void Renderer::renderPlayerCharacter(float px, float py, const Player &player)
{
    const float charSize = std::max(8.f, _tileSize * 0.5f);
    const float charX = px + _tileSize / 2.f - charSize / 2.f;
    const float charY = py + _tileSize / 2.f - charSize / 2.f;

    sf::Color teamColor = const_cast<PlayerController &>(_players).getTeamColor(player.team);

    const sf::Texture *texture = &_playerTexture;
    bool tintWithTeamColor = true;

    if (player.skin == PlayerSkin::Jfk) {
        texture = &_jfkTexture;
        tintWithTeamColor = false;
    } else if (player.skin == PlayerSkin::Jee) {
        texture = &_jeeTexture;
        tintWithTeamColor = false;
    }

    sf::Sprite sprite(*texture);
    sprite.setTextureRect(sf::IntRect(0, 0,
        static_cast<int>(texture->getSize().x),
        static_cast<int>(texture->getSize().y)));
    sprite.setOrigin(texture->getSize().x / 2.f, texture->getSize().y / 2.f);

    float scale = std::min(
        charSize / static_cast<float>(texture->getSize().x),
        charSize / static_cast<float>(texture->getSize().y));

    sprite.setScale(player.orientation == 2 ? -scale : scale, scale);

    if (tintWithTeamColor)
        sprite.setColor(teamColor);
    else
        sprite.setColor(sf::Color::White);

    sprite.setPosition(charX + charSize / 2.f, charY + charSize / 2.f);
    _window.draw(sprite);

    const float arrowSize = charSize * 0.3f;
    sf::ConvexShape arrow(3);

    const float centerX = charX + charSize / 2.f;
    const float centerY = charY + charSize / 2.f;

    switch (player.orientation)
    {
    case 0:
        arrow.setPoint(0, sf::Vector2f(centerX + arrowSize, centerY));
        arrow.setPoint(1, sf::Vector2f(centerX - arrowSize / 2.f, centerY - arrowSize / 2.f));
        arrow.setPoint(2, sf::Vector2f(centerX - arrowSize / 2.f, centerY + arrowSize / 2.f));
        break;
    case 1:
        arrow.setPoint(0, sf::Vector2f(centerX, centerY - arrowSize));
        arrow.setPoint(1, sf::Vector2f(centerX - arrowSize / 2.f, centerY + arrowSize / 2.f));
        arrow.setPoint(2, sf::Vector2f(centerX + arrowSize / 2.f, centerY + arrowSize / 2.f));
        break;
    case 2:
        arrow.setPoint(0, sf::Vector2f(centerX - arrowSize, centerY));
        arrow.setPoint(1, sf::Vector2f(centerX + arrowSize / 2.f, centerY + arrowSize / 2.f));
        arrow.setPoint(2, sf::Vector2f(centerX + arrowSize / 2.f, centerY - arrowSize / 2.f));
        break;
    case 3:
        arrow.setPoint(0, sf::Vector2f(centerX, centerY + arrowSize));
        arrow.setPoint(1, sf::Vector2f(centerX + arrowSize / 2.f, centerY - arrowSize / 2.f));
        arrow.setPoint(2, sf::Vector2f(centerX - arrowSize / 2.f, centerY - arrowSize / 2.f));
        break;
    default:
        break;
    }

    arrow.setFillColor(sf::Color::White);
    _window.draw(arrow);

    if (_selectedPlayerId.has_value() && _selectedPlayerId.value() == player.id)
    {
        sf::RectangleShape highlight(sf::Vector2f(charSize + 4.f, charSize + 4.f));
        highlight.setFillColor(sf::Color(0, 0, 0, 0));
        highlight.setOutlineThickness(2.f);
        highlight.setOutlineColor(sf::Color(255, 255, 100, 200));
        highlight.setPosition(charX - 2.f, charY - 2.f);
        _window.draw(highlight);
    }

    sf::Text playerInfo;
    playerInfo.setFont(_font);
    playerInfo.setCharacterSize(10);
    playerInfo.setFillColor(sf::Color::White);
    playerInfo.setString("#" + std::to_string(player.id) + " L" + std::to_string(player.level));
    playerInfo.setPosition(charX, charY - 15.f);
    _window.draw(playerInfo);
}

void Renderer::handleClick(const sf::RenderWindow &window, const sf::Vector2i &mousePos, const sf::View &view)
{
    sf::Vector2f uiPos = window.mapPixelToCoords(mousePos, window.getDefaultView());
    sf::FloatRect buttonRect(1080.f, 10.f, 180.f, 26.f);
    if (buttonRect.contains(uiPos))
    {
        toggleDebugPanel();
        return;
    }

    sf::Vector2f world = window.mapPixelToCoords(mousePos, view);
    float radius = std::max(4.f, _tileSize * 0.3f);

    for (const std::pair<const int, Player> &entry : _players.getPlayers())
    {
        const Player &player = entry.second;
        float cx = _offsetX + static_cast<float>(player.x) * _tileSize + _tileSize / 2.f;
        float cy = _offsetY + static_cast<float>(player.y) * _tileSize + _tileSize / 2.f;

        float dx = world.x - cx;
        float dy = world.y - cy;
        if (dx * dx + dy * dy <= radius * radius)
        {
            _selectedPlayerId = player.id;
            return;
        }
    }
    _selectedPlayerId = std::nullopt;
}

void Renderer::clearSelectedPlayer()
{
    _selectedPlayerId = std::nullopt;
}

void Renderer::toggleDebugPanel()
{
    _showDebugPanel = !_showDebugPanel;
}

void Renderer::renderPlayerPanel()
{
    if (!_selectedPlayerId.has_value())
        return;

    const std::map<int, Player> &players = _players.getPlayers();
    std::map<int, Player>::const_iterator it = players.find(_selectedPlayerId.value());
    if (it == players.end())
    {
        _selectedPlayerId = std::nullopt;
        return;
    }

    const Player &p = it->second;

    static const std::string RESOURCE_NAMES[7] = {
        "food", "linemate", "deraumere", "sibur", "mendiane", "phiras", "thystame"};

    sf::RectangleShape bar(sf::Vector2f(1280.f, 140.f));
    bar.setFillColor(sf::Color(15, 15, 20, 220));
    bar.setPosition(0.f, 580.f);
    _window.draw(bar);

    sf::RectangleShape line(sf::Vector2f(1280.f, 2.f));
    line.setFillColor(sf::Color(80, 80, 100));
    line.setPosition(0.f, 580.f);
    _window.draw(line);

    sf::Text info;
    info.setFont(_font);
    info.setCharacterSize(13);
    info.setFillColor(sf::Color(220, 220, 255));

    static const std::string ORIENTATIONS[5] = {"", "N", "E", "S", "W"};
    std::string orientation = (p.orientation >= 1 && p.orientation <= 4) ? ORIENTATIONS[p.orientation] : "?";

    std::string left =
        "Player #" + std::to_string(p.id) + "\n" +
        "Team:   " + p.team + "\n" +
        "Level:  " + std::to_string(p.level) + "\n" +
        "Pos:    (" + std::to_string(p.x) + ", " + std::to_string(p.y) + ")\n" +
        "Orient: " + orientation;

    info.setString(left);
    info.setPosition(20.f, 588.f);
    _window.draw(info);

    sf::Text inv;
    inv.setFont(_font);
    inv.setCharacterSize(13);
    inv.setFillColor(sf::Color(180, 255, 180));

    std::string invStr = "Inventory:\n";
    for (int i = 0; i < 7; ++i)
    {
        invStr += RESOURCE_NAMES[i] + ": " + std::to_string(p.inventory[i]);
        if (i < 6)
            invStr += "   ";
        if (i == 3)
            invStr += "\n";
    }

    inv.setString(invStr);
    inv.setPosition(300.f, 588.f);
    _window.draw(inv);
}