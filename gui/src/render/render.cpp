#include "../../include/render/render.hpp"

#include <algorithm>

namespace {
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
    sf::Color(255, 80, 80)
};
}

Renderer::Renderer(sf::RenderWindow &window, const World &world, const PlayerController &players)
    : _window(window), _world(world), _players(players)
{
    if (!_font.loadFromFile("gui/assets/font.ttf"))
        throw std::runtime_error("Cannot load font");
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
    if (!_world.isInitialized() || _world.getWidth() <= 0 || _world.getHeight() <= 0) {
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
    if (_world.isInitialized()) {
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
    for (const std::string &line : _debugLines) {
        std::string display = line.size() > 35 ? line.substr(0, 35) + "..." : line;
        lineText.setString(display);
        lineText.setPosition(985.f, y);
        _window.draw(lineText);
        y += 15.f;
    }
}

void Renderer::renderMap()
{
    sf::RectangleShape tile(sf::Vector2f(_tileSize - 1.f, _tileSize - 1.f));
    tile.setFillColor(sf::Color(35, 35, 42));
    tile.setOutlineThickness(1.f);
    tile.setOutlineColor(sf::Color(60, 60, 75));

    sf::RectangleShape glow(sf::Vector2f(_tileSize - 1.f, _tileSize - 1.f));
    glow.setFillColor(sf::Color(0, 0, 0, 0));
    glow.setOutlineThickness(3.f);
    glow.setOutlineColor(sf::Color(255, 220, 50, 200));

    for (int y = 0; y < _world.getHeight(); ++y) {
        for (int x = 0; x < _world.getWidth(); ++x) {
            float px = _offsetX + static_cast<float>(x) * _tileSize;
            float py = _offsetY + static_cast<float>(y) * _tileSize;
            tile.setPosition(px, py);
            _window.draw(tile);

            if (_world.isIncanting(x, y)) {
                glow.setPosition(px, py);
                _window.draw(glow);
            }
        }
    }
}

void Renderer::renderResources()
{
    sf::CircleShape circle;

    for (int y = 0; y < _world.getHeight(); ++y) {
        for (int x = 0; x < _world.getWidth(); ++x) {
            const Tile &tile = _world.getTile(x, y);
            const float tx = _offsetX + static_cast<float>(x) * _tileSize + 2.f;
            const float ty = _offsetY + static_cast<float>(y) * _tileSize + 2.f;
            const float dot = std::max(2.f, _tileSize * 0.08f);
            int col = 0;

            for (int r = 0; r < 7; ++r) {
                if (tile.resources[static_cast<std::size_t>(r)] <= 0) {
                    continue;
                }
                circle.setRadius(dot);
                circle.setFillColor(RESOURCE_COLORS[r]);
                circle.setPosition(tx + static_cast<float>(col) * (dot * 2.f + 2.f), ty);
                _window.draw(circle);
                ++col;
            }
        }
    }
}

void Renderer::renderPlayers()
{
    const float radius = std::max(4.f, _tileSize * 0.3f);
    sf::CircleShape circle(radius);
    circle.setOutlineThickness(2.f);
    circle.setOutlineColor(sf::Color::White);

    for (const std::pair<const int, Player> &entry : _players.getPlayers()) {
        const Player &player = entry.second;
        const float cx = _offsetX + static_cast<float>(player.x) * _tileSize + _tileSize / 2.f - radius;
        const float cy = _offsetY + static_cast<float>(player.y) * _tileSize + _tileSize / 2.f - radius;
        circle.setFillColor(const_cast<PlayerController &>(_players).getTeamColor(player.team));
        circle.setPosition(cx, cy);
        _window.draw(circle);
    }
}

