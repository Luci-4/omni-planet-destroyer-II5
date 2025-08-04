#pragma once
#include "grid.hpp"

namespace world
{
class FailingSandSimulator
{
public:
    explicit FailingSandSimulator(Vector2 const& offset): grid_{offset} {}

    void update(std::optional<Vector2> const& position, bool const alternate_type);
    void render() const;
    void debug_grid() const;
private:
    void add_element(Vector2 const& position);
    void move_particle(GridIndex const& index);

    void move_sand(GridIndex const& from);
    void move_water(GridIndex const& from);
    void move_stone(GridIndex const& from);

    bool move_down(GridIndex const& from);
    bool move_left(GridIndex const& from);
    bool move_right(GridIndex const& from);
    bool move_diagonal_left(GridIndex const& from);
    bool move_diagonal_right(GridIndex const& from);

    bool move(GridIndex const& from, GridIndex const& to);
    bool valid_move_target(AtomicParticle const& from, AtomicParticle const& to) const;
    bool can_move_horizontal(GridIndex const& from_idx) const;

    ElementType current_element_{ElementType::Sand};
    Grid grid_;
};

} // namespace world

