#pragma once
#include <raylib.h>
#include "utils/nontransferable.hpp"
#include "constants.hpp"
#include "world/world.hpp"

struct Player 
{
    Vector2 position {};
    static constexpr uint16_t SPEED {600};

    void update(float const delta);
    void render() const;
};

struct PlayerSetState
{
    struct {
        bool debug_render: 1 {false};
        bool is_left_button_down: 1 {false};
        bool was_right_button_pressed: 1 {false};
    } flags;
    float wheel{0.f};
};


class Game : public utils::nontransferable
{
public:
    Game();
    ~Game();

    void run();

private:
    Camera2D get_default_camera() const
    {
        constexpr Vector2 offset {SCREEN_WIDTH / 2.f, SCREEN_HEIGHT / 2.f};
        return {.offset = offset, .target = player.position, .rotation = 0.f, .zoom = 1.f};
    }
    void poll();
    void update();
    void debug_render() const;
    void render() const;
    void world_render() const;

    void ui_render() const;
 
    Player player;
    PlayerSetState player_state_;
    PhysicalWorld world_{Vector2{0.f, 0.f}};
    Camera2D camera_{};
};
