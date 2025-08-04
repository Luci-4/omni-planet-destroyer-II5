#include <numeric>
#include "input.hpp"

namespace input 
{

namespace 
{
ButtonState get_mouse_state(MouseButton const button_tag)
{
    if (IsMouseButtonPressed(button_tag))
    {
        return ButtonState::PressedOnce;
    }
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        return ButtonState::Down;
    }
    return ButtonState::None;
}

} // namespace

Input poll()
{
    constexpr auto MAX_EVENT_COUNT {std::numeric_limits<std::underlying_type_t<Event>>::max()};
    Input input;
    input.events.reserve(MAX_EVENT_COUNT);

    if (IsKeyDown(KEY_W)) input.events.emplace_back(Event::MoveUp);
    if (IsKeyDown(KEY_S)) input.events.emplace_back(Event::MoveDown);
    if (IsKeyDown(KEY_A)) input.events.emplace_back(Event::MoveLeft);
    if (IsKeyDown(KEY_D)) input.events.emplace_back(Event::MoveRight);

    if (IsKeyDown(KEY_D)) input.events.emplace_back(Event::MoveRight);
    input.debug_change = IsKeyPressed(KEY_R);
    input.wheel = GetMouseWheelMove();
    input.left_mouse = get_mouse_state(MOUSE_BUTTON_LEFT);
    input.right_mouse = get_mouse_state(MOUSE_BUTTON_RIGHT);
    return input; 
}

} // namespace input
 
