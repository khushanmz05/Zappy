#include "../../include/render/Render.hpp"

#include <algorithm>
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
    _window.clear(sf::Color(18, 18, 22));
    if (_world.isInitialized())
    {
        computeLayout();
        renderMap();
        renderResources();
        renderPlayers();
    }
    renderDebugPanel();
    _window.display();
}

void Renderer::renderDebugPanel()
{
    sf::RectangleShape panel(sf::Vector2f(300.f, 720.f));
    panel.setFillColor(sf::Color(0, 0, 0, 160));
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

            // scale texture to tile size
            tile.setTextureRect(sf::IntRect(0, 0, static_cast<int>(_tileSize), static_cast<int>(_tileSize)));
            tile.setPosition(px, py);
            _window.draw(tile);

            // draw grid line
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

void Renderer::renderPlayerCharacter(float px, float py, const Player &player)
{
    const float charSize = std::max(8.f, _tileSize * 0.5f);
    const float charX = px + _tileSize / 2.f - charSize / 2.f;
    const float charY = py + _tileSize / 2.f - charSize / 2.f;

    // Get team color
    sf::Color teamColor = const_cast<PlayerController &>(_players).getTeamColor(player.team);

    // Draw character body
    sf::RectangleShape character(sf::Vector2f(charSize, charSize));
    character.setFillColor(teamColor);
    character.setPosition(charX, charY);
    _window.draw(character);

    // Draw orientation indicator (directional arrow)
    const float arrowSize = charSize * 0.3f;
    sf::ConvexShape arrow(3);

    // Set arrow points based on orientation (0=East, 1=North, 2=West, 3=South)
    const float centerX = charX + charSize / 2.f;
    const float centerY = charY + charSize / 2.f;

    switch (player.orientation)
    {
    case 0: // East
        arrow.setPoint(0, sf::Vector2f(centerX + arrowSize, centerY));
        arrow.setPoint(1, sf::Vector2f(centerX - arrowSize / 2.f, centerY - arrowSize / 2.f));
        arrow.setPoint(2, sf::Vector2f(centerX - arrowSize / 2.f, centerY + arrowSize / 2.f));
        break;
    case 1: // North
        arrow.setPoint(0, sf::Vector2f(centerX, centerY - arrowSize));
        arrow.setPoint(1, sf::Vector2f(centerX - arrowSize / 2.f, centerY + arrowSize / 2.f));
        arrow.setPoint(2, sf::Vector2f(centerX + arrowSize / 2.f, centerY + arrowSize / 2.f));
        break;
    case 2: // West
        arrow.setPoint(0, sf::Vector2f(centerX - arrowSize, centerY));
        arrow.setPoint(1, sf::Vector2f(centerX + arrowSize / 2.f, centerY + arrowSize / 2.f));
        arrow.setPoint(2, sf::Vector2f(centerX + arrowSize / 2.f, centerY - arrowSize / 2.f));
        break;
    case 3: // South
        arrow.setPoint(0, sf::Vector2f(centerX, centerY + arrowSize));
        arrow.setPoint(1, sf::Vector2f(centerX + arrowSize / 2.f, centerY - arrowSize / 2.f));
        arrow.setPoint(2, sf::Vector2f(centerX - arrowSize / 2.f, centerY - arrowSize / 2.f));
        break;
    }

    arrow.setFillColor(sf::Color::White);
    _window.draw(arrow);

    // Draw selection highlight if this is the selected player
    if (_selectedPlayerID == player.id)
    {
        sf::RectangleShape highlight(sf::Vector2f(charSize + 4.f, charSize + 4.f));
        highlight.setFillColor(sf::Color(0, 0, 0, 0));
        highlight.setOutlineThickness(2.f);
        highlight.setOutlineColor(sf::Color(255, 255, 100, 200));
        highlight.setPosition(charX - 2.f, charY - 2.f);
        _window.draw(highlight);
    }

    // Draw player info (ID and level) above character
    sf::Text playerInfo;
    playerInfo.setFont(_font);
    playerInfo.setCharacterSize(10);
    playerInfo.setFillColor(sf::Color::White);
    playerInfo.setString("#" + std::to_string(player.id) + " L" + std::to_string(player.level));
    playerInfo.setPosition(charX, charY - 15.f);
    _window.draw(playerInfo);
}
