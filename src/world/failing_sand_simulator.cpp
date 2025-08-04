#include <spdlog/spdlog.h>
#include "failing_sand_simulator.hpp"
#include "utils/randoms.hpp"
#include <box2d/box2d.h>

namespace world 
{

void FailingSandSimulator::add_element(Vector2 const& position)
{
    auto const grid_index {grid_.position_to_index(position)};
    if (!grid_index.has_value())
    {
        spdlog::warn("clicking outside the grid");
        return;
    }
    grid_.at(*grid_index).type = current_element_;
}

void FailingSandSimulator::move_particle(GridIndex const& index)
{
    auto& element {grid_.at(index)};
    switch (element.type)
    {
        case ElementType::Empty: return;
        case ElementType::Stone:
            move_stone(index);
            return;
        case ElementType::Sand: 
            move_sand(index);
            return;
        case ElementType::Water: 
            move_water(index);
            return;
    }
}

void FailingSandSimulator::move_stone(GridIndex const& from)
{
    move_down(from);
}

void FailingSandSimulator::move_water(GridIndex const& from)
{
    if (move_down(from)) return;
    if (utils::Random::choice())
    {
        if (move_diagonal_right(from) || move_diagonal_left(from)) return;
    } else {
        if (move_diagonal_left(from) || move_diagonal_right(from)) return;
    }
    
    // if (!can_move_horizontal(from)) return;
    if (utils::Random::choice())
    {
        move_left(from) || move_right(from);
        return;
    } 
    move_right(from) || move_left(from);
}

void FailingSandSimulator::move_sand(GridIndex const& from)
{
    if (move_down(from)) return;
    if (utils::Random::choice())
    {
        if (move_diagonal_left(from)) return;
        move_diagonal_right(from);
    }
    if (move_diagonal_right(from)) return;
    move_diagonal_left(from);
}

bool FailingSandSimulator::move_down(GridIndex const& from)
{
    const auto [y, x] = from;
    return move(from, {y + 1, x});
}

bool FailingSandSimulator::move_left(GridIndex const& from)
{
    const auto [y, x] = from;
    return move(from, {y, x - 1});
}

bool FailingSandSimulator::move_right(GridIndex const& from)
{
    const auto [y, x] = from;
    return move(from, {y, x + 1});
}

bool FailingSandSimulator::move_diagonal_left(GridIndex const& from)
{
    const auto [y, x] = from;
    return move(from, {y + 1, x - 1});
}

bool FailingSandSimulator::move_diagonal_right(GridIndex const& from)
{
    const auto [y, x] = from;
    return move(from, {y + 1, x + 1});
}

bool FailingSandSimulator::can_move_horizontal(GridIndex const& from_idx) const
{
    auto const [y, x] = from_idx;
    return !((grid_.valid_index({y, x - 1}) ? grid_.at({y, x - 1}).is_empty() : false) 
         && (grid_.valid_index({y, x + 1}) ? grid_.at({y, x + 1}).is_empty() : false));
}

bool FailingSandSimulator::valid_move_target(AtomicParticle const& from, AtomicParticle const& to) const
{
    return !from.moved && ((from.type != to.type && to.type == ElementType::Water) || to.is_empty());
}

bool FailingSandSimulator::move(GridIndex const& from, GridIndex const& to)
{
    if (!grid_.valid_index(to) || !grid_.valid_index(from))
    {
        return false;
    }

    auto& old_element {grid_.at(from)};
    auto& new_element {grid_.at(to)};
    if (!valid_move_target(old_element, new_element)) return false;

    auto const previous_type {new_element.type};
    new_element.type = old_element.type;
    new_element.moved = true;
    old_element.type = previous_type;
    return true;
}

void FailingSandSimulator::update(std::optional<Vector2> const& position, bool const alternate_type)
{
    if (alternate_type)
    {
        current_element_ = current_element_ == ElementType::Sand ? ElementType::Water : ElementType::Sand;
    }

    if (position.has_value()) 
    {
       add_element(*position);
    }

    for (YIndex y {0}, total_width {grid_.width()}; y < total_width; ++y) 
    {
        for (XIndex x{0}, total_height {grid_.height()}; x < total_height; ++x)
        {
            grid_.at({y, x}).moved = false;
        }
    }
    
    for (YIndex y {0}, total_width {grid_.width()}; y < total_width; ++y) 
    {
        for (XIndex x{0}, total_height {grid_.height()}; x < total_height; ++x)
        {
            move_particle({y, x});
        }
    }
}

void FailingSandSimulator::render() const
{
    grid_.render();
}

void FailingSandSimulator::debug_grid() const
{
    grid_.debug_render();
}

} // namespace world

