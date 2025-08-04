#include "grid.hpp"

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
        DrawLine(offset_.x, row_positon, constants::SCREEN_WIDTH, row_positon, DARKGRAY);
    }
    
    for (XIndex x_index{}, total_height{++height()}; x_index < total_height; ++x_index)
    {
        auto const column_position {x_index.get() * ELEMENT_SIZE + offset_.x};
        DrawLine(column_position, offset_.y, column_position, constants::SCREEN_HEIGHT, DARKGRAY);
    }
}

