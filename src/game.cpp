#include "game.hpp"
#include <algorithm>
#include <cmath>


void Player::update(float const delta) 
{
    auto const diff {SPEED * delta};
    if (IsKeyDown(KEY_W)) position.y -= diff;
    if (IsKeyDown(KEY_S)) position.y += diff;
    if (IsKeyDown(KEY_A)) position.x -= diff;
    if (IsKeyDown(KEY_D)) position.x += diff;
}


void Player::render() const
{
    DrawRectangle(position.x, position.y, 10, 10, RED);
}

Game::Game()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Are you sure?");
    SetTargetFPS(60);
}

Game:: ~Game()
{
    CloseWindow();
}

void Game::run()
{
    camera_ = get_default_camera();
    while (!WindowShouldClose())
    {
        poll();
        update();
        render();
    }
}

void Game::poll()
{
    player_state_.wheel = GetMouseWheelMove();
    player_state_.flags.is_left_button_down = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    player_state_.flags.was_right_button_pressed = IsMouseButtonPressed(MOUSE_BUTTON_RIGHT);
    if (IsKeyPressed(KEY_R)) 
    {
        player_state_.flags.debug_render = !player_state_.flags.debug_render;
    }
}

void Game::update()
{
    float const delta {GetFrameTime()}; 

    if (player_state_.wheel != 0.f)
    {
        float scale = 0.2f * player_state_.wheel;
        camera_.zoom = std::clamp(expf(logf(camera_.zoom)+scale), 0.125f, 64.0f);
    }
    camera_.target = player.position;

    std::optional<Vector2> current_mouse_position{};
    if (player_state_.flags.is_left_button_down)
    {
        auto const screen_position {GetMousePosition()};
        current_mouse_position = GetScreenToWorld2D(screen_position, camera_);
        if (player_state_.flags.debug_render)
        {
            std::string const pos_text {"Pos x: " + std::to_string(current_mouse_position->x) + " y: " + std::to_string(current_mouse_position->y)};
            DrawText(pos_text.c_str(), screen_position.x, screen_position.y, 20, RED);
        }
    }
    world_.update(delta, current_mouse_position, player_state_.flags.was_right_button_pressed);
    player.update(delta);
}


void Game::debug_render() const
{
    world_.debug_grid();
}

void Game::render() const
{
    BeginDrawing();
    ClearBackground(SKYBLUE);
    world_render();
    ui_render();
    EndDrawing();
}

void Game::world_render() const
{
    BeginMode2D(camera_);
    world_.render();
    player.render();
    if (player_state_.flags.debug_render)
    {
        debug_render();
    }
    DrawText("This is the 0,0 point", 0, 0, 10, RED);
    EndMode2D();
}

void Game::ui_render() const
{
    DrawFPS(0, 0);
    std::string const player_pos_text {"Player position x: " + std::to_string(player.position.x) + " y: " + std::to_string(player.position.y)};
    DrawText(player_pos_text.c_str(), 0, 21, 20, RED);
    DrawText("Press R to enable debug render", 0, 40, 20, GREEN);
}
