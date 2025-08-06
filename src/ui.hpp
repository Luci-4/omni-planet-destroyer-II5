#pragma once
#include <raylib.h>
#include <string>

namespace rendering 
{

inline void ui(Vector2 const& player)
{
    DrawFPS(0, 0);
    std::string const player_pos_text {
        "Player position x: " 
        + std::to_string(player.x) 
        +"m"
        + " y: " 
        + std::to_string(player.y)
        + "m"
    };
    DrawText(player_pos_text.c_str(), 0, 21, 20, RED);
    DrawText("Press R to enable debug render", 0, 40, 20, GREEN);
}

} // namespace rendering 

