#include <spdlog/spdlog.h>
#include "world.hpp"
#include "randoms.hpp"


AtomicParticle& Grid::at(GridIndex const& index_pair)
{
    return at(index_pair.first, index_pair.second);
}

AtomicParticle& Grid::at(YIndex const& yidx, XIndex const& xidx)
{
    return (*storage_)[yidx.get()][xidx.get()];
}

AtomicParticle const& Grid::at(GridIndex const& index_pair) const
{
    return at(index_pair.first, index_pair.second);
}

AtomicParticle const& Grid::at(YIndex const& yidx, XIndex const& xidx) const
{
    return (*storage_)[yidx.get()][xidx.get()];
}

std::optional<GridIndex> Grid::position_to_index(Vector2 const& position) const
{
    if (position.x < offset_.x || position.y < offset_.y) return std::nullopt;
    XIndex const x_idx {static_cast<uint32_t>(offset_.x + position.x) / ELEMENT_SIZE};
    YIndex const y_idx {static_cast<uint32_t>(offset_.y + position.y) / ELEMENT_SIZE};
    if (x_idx.get() > X_ELEMENT_COUNT || y_idx.get() > Y_ELEMENT_COUNT) return std::nullopt;
    return std::make_optional<GridIndex>(YIndex{y_idx}, XIndex{x_idx});
}

void Grid::render() const
{
    constexpr Vector2 size_vec {ELEMENT_SIZE, ELEMENT_SIZE};
    for (YIndex row_idx {0}; row_idx < width(); ++row_idx)
    {
        for (XIndex column_idx {0}; column_idx < height(); ++column_idx)
        {
            Vector2 const draw_position { column_idx.get() * ELEMENT_SIZE + offset_.x,
                row_idx.get() * ELEMENT_SIZE + offset_.y };
            auto const& element {at(row_idx, column_idx)};
            DrawRectangleV(draw_position, size_vec, element_color(element.type));
        }
    }
}

void Grid::debug_render() const
{
    for (YIndex y_index{}, total_width {++width()}; y_index < total_width; ++y_index)
    {
        auto const row_positon {y_index.get() * ELEMENT_SIZE + offset_.y};
        DrawLine(offset_.x, row_positon, SCREEN_WIDTH, row_positon, DARKGRAY);
    }
    
    for (XIndex x_index{}, total_height{++height()}; x_index < total_height; ++x_index)
    {
        auto const column_position {x_index.get() * ELEMENT_SIZE + offset_.x};
        DrawLine(column_position, offset_.y, column_position, SCREEN_HEIGHT, DARKGRAY);
    }
}

void PhysicalWorld::add_water(Vector2 const& position)
{
    auto const grid_index {grid_.position_to_index(position)};
    if (!grid_index.has_value())
    {
        spdlog::warn("clicking outside the grid");
        return;
    }
    grid_.at(*grid_index).type = ElementType::Sand;
}

void PhysicalWorld::move_particle(GridIndex const& index)
{
    auto& element {grid_.at(index)};
    switch (element.type)
    {
        case ElementType::Empty: return;
        case ElementType::Sand: 
            move_sand(index);
            return;
        case ElementType::Water: 
            move_water(index);
            return;
    }
}

void PhysicalWorld::move_water(GridIndex const& from)
{
    if (move_down(from)) return;
    if (Random::choice())
    {
        if (move_diagonal_right(from)) return;
        if (move_diagonal_left(from)) return;
    } else {
        if (move_diagonal_left(from)) return;
        if (move_diagonal_right(from)) return;
    }
    
    if (Random::choice())
    {
        if (move_left(from)) return;
        move_right(from);
        return;
    } 

    if (move_right(from)) return;
    move_left(from);
}

void PhysicalWorld::move_sand(GridIndex const& from)
{
    if (move_down(from)) return;
    if (Random::choice())
    {
        if (move_diagonal_left(from)) return;
        move_diagonal_right(from);
    }
    if (move_diagonal_right(from)) return;
    move_diagonal_left(from);
}

bool PhysicalWorld::move_down(GridIndex const& from)
{
    const auto [y, x] = from;
    return move(from, {y + 1, x});
}

bool PhysicalWorld::move_left(GridIndex const& from)
{
    const auto [y, x] = from;
    return move(from, {y, x - 1});
}

bool PhysicalWorld::move_right(GridIndex const& from)
{
    const auto [y, x] = from;
    return move(from, {y, x + 1});
}

bool PhysicalWorld::move_diagonal_left(GridIndex const& from)
{
    const auto [y, x] = from;
    return move(from, {y + 1, x - 1});
}

bool PhysicalWorld::move_diagonal_right(GridIndex const& from)
{
    const auto [y, x] = from;
    return move(from, {y + 1, x + 1});
}

bool PhysicalWorld::move(GridIndex const& from, GridIndex const& to)
{
    if (!grid_.valid_index(to) || !grid_.valid_index(from))
    {
        return false;
    }

    auto& old_element {grid_.at(from)};
    auto& new_element {grid_.at(to)};
    if (new_element.is_empty() && !old_element.moved)
    {
        new_element.type = old_element.type;
        new_element.moved = true;
        old_element.type = ElementType::Empty;
        return true;
    }
    return false;
}

void PhysicalWorld::update(float const delta, std::optional<Vector2> const& position)
{
    if (position.has_value()) 
    {
       add_water(*position);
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

void PhysicalWorld::render() const
{
    grid_.render();
}

void PhysicalWorld::debug_grid() const
{
    grid_.debug_render();
}

