#include "game.hpp"
#include <algorithm>
#include <cmath>
#include <spdlog/spdlog.h>
#include "constants.hpp"
#include "ui.hpp"
#include "renderer.hpp"

namespace game
{

namespace 
{

constexpr Camera2D get_default_camera()
{
    constexpr Vector2 offset {constants::SCREEN_WIDTH / 2.f, constants::SCREEN_HEIGHT / 2.f};
    return {.offset = offset, .target = {}, .rotation = 0.f, .zoom = 1.f};
}

Vector2 calculate_player_movement(float const delta, std::vector<input::Event> const& events)
{
    Vector2 movement {0.f, 0.f};
    auto const diff {delta * constants::PLAYER_SPEED};
    for (auto& event : events)
    {
        switch (event)
        {
            case input::Event::MoveUp: movement.y -= diff; break;
            case input::Event::MoveDown: movement.y += diff; break;
            case input::Event::MoveRight: movement.x += diff; break;
            case input::Event::MoveLeft: movement.x -= diff; break;
            default: break;
        }
    }
    return movement;
}

} // namespace 

void Player::render() const
{
    auto width = 0.5_m;
    auto height = 1.9_m;
    DrawRectangle(constants::meters_to_pixels(position.x), constants::meters_to_pixels(position.y), constants::meters_to_pixels(width), constants::meters_to_pixels(height), RED);
}

Game::Game(): camera_{get_default_camera()}
{
    InitWindow(constants::SCREEN_WIDTH, constants::SCREEN_HEIGHT, "Are you sure?");
    SetTargetFPS(60);
}

Game::~Game()
{
    CloseWindow();
}

void Game::run()
{
    while (!WindowShouldClose())
    {
        const auto in {input::poll()};
        if (in.debug_change)
        {
            debug_render_ = !debug_render_;
        }
        update(in);
        render();
    }
}

void Game::update(input::Input const& events)
{
    float const delta {GetFrameTime()};
    if (delta > constants::TIME_STEP)
    {
        spdlog::warn("Exceeding step time by: {}s", delta - constants::TIME_STEP);
    }

    if (events.wheel != 0.f)
    {
        float scale = 0.2f * events.wheel;
        camera_.zoom = std::clamp(expf(logf(camera_.zoom) + scale), 0.125f, 64.0f);
    }
    camera_.target = constants::meters_to_pixels(player.position);

    // world_.update(delta, current_mouse_position, player_state_.flags.was_right_button_pressed);
    world_.update(delta);

    auto [x_offset, y_offset] = calculate_player_movement(delta, events.events);
    player.position.x += x_offset;
    player.position.y += y_offset;
}


void Game::render() const
{
    BeginDrawing();
    ClearBackground(SKYBLUE);
    rendering::render({}); // world_render <---- finished refactoring here
    world_render();
    rendering::ui(player.position);
    EndDrawing();
}

void Game::debug_render() const {

}

void Game::world_render() const
{
    BeginMode2D(camera_);
    world_.render();
    player.render();
    if (debug_render_)
    {
        debug_render();
    }
    DrawText("This is the 0,0 point", 0, 0, 20, RED);
    EndMode2D();
}


} // namespace game
 
