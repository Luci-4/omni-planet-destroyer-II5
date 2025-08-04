#pragma once
#include <cstdint>

namespace constants
{

constexpr uint16_t SCREEN_WIDTH {800};
constexpr uint16_t SCREEN_HEIGHT {600};
constexpr float METER_TO_PIXEL_FACTOR {50.f};
constexpr float TIME_STEP {1.f/60.f};
constexpr float PLAYER_SPEED {600};

constexpr float to_pixels(float const meters)
{
    return meters * METER_TO_PIXEL_FACTOR;
}

constexpr float to_meters(float const pixels)
{
    return pixels * 1.f / METER_TO_PIXEL_FACTOR;
}

} // namespace constants

