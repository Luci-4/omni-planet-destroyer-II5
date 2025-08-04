#pragma once
#include <cstdint>
#include <vector>
#include <raylib.h>

namespace input 
{

enum class Event : uint8_t
{
    MoveUp,
    MoveDown,
    MoveLeft,
    MoveRight,
    ZoomOut,
    ZoomIn,
    ChangeDebugRendering,
};

enum class ButtonState 
{
    None,
    PressedOnce,
    Down,
};

struct Input
{
    std::vector<Event> events;
    ButtonState left_mouse;
    ButtonState right_mouse;
    float wheel {0.f};
    bool debug_change{false};
};

Input poll();

} // namespace input 

