#pragma once
#include "raylib.h"
#include <cstdint>


namespace constants
{

constexpr uint16_t SCREEN_WIDTH {800};
constexpr uint16_t SCREEN_HEIGHT {600};
constexpr float METER_TO_PIXEL_FACTOR {50.f};
constexpr float TIME_STEP {1.f/60.f};
constexpr float PLAYER_SPEED {12};



struct Meters {
    float value;
    constexpr Meters(float value): value(value){}
    constexpr operator float() const {return value;}
};

struct Pixels {
    float value;
    constexpr Pixels(float value): value(value){}
    constexpr operator float() const {return value;}
};


constexpr float pixels_to_meters(float const pixels)
{
    return pixels * 1.f / METER_TO_PIXEL_FACTOR;
}

constexpr float meters_to_pixels(float const meters)
{
    return meters * METER_TO_PIXEL_FACTOR;
}

constexpr Vector2 pixels_to_meters(Vector2 const pixels)
{
    return Vector2{pixels_to_meters(pixels.x), pixels_to_meters(pixels.y)};
}

constexpr Vector2 meters_to_pixels(Vector2 const meters)
{
    return Vector2{meters_to_pixels(meters.x), meters_to_pixels(meters.y)};
}

} // namespace constants


constexpr constants::Meters operator""_m(long double value){
    return constants::Meters(static_cast<float>(value));
}

constexpr constants::Pixels operator""_p(long double value) {
    return constants::Pixels(static_cast<float>(value));
}
