#pragma once
#include <raylib.h>
#include "utils/nontransferable.hpp"
#include "world/world.hpp"
#include "input.hpp"

namespace game
{

struct Player 
{
    Vector2 position {};
    void render() const;
};

class Game : public utils::nontransferable
{
public:
    Game();
    ~Game();
    void run();
private:
    void update(input::Input const& events);

    void debug_render() const;
    void render() const;
    void world_render() const;
    void ui_render() const;

    Player player;
    Camera2D camera_;
    world::World world_;
    bool debug_render_{false};
};

} // namespace game

