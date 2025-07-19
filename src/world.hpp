#pragma once
#include "constants.hpp"
#include <optional>
#include <raylib.h>
#include <array>
#include <memory>
#include "strong_alias.hpp"

// TODO(ig): move almost all of those defs to the cpp

enum class ElementType : uint8_t
{
    Empty,
    Water,
    Sand
};

inline Color element_color(ElementType type)
{
    switch (type)
    {
        case ElementType::Empty: return BLANK;
        case ElementType::Water: return BLUE;
        case ElementType::Sand: return YELLOW;
    }
    return BLANK;
}

// If any performance problems will arise,
// split up this class into many grids with a single data type and use double buffering
struct AtomicParticle
{
    ElementType type{ElementType::Empty};
    bool is_empty() const
    {
        return type == ElementType::Empty;
    }
    bool moved{false};
};

DECLARE_STRONG_TYPE(uint32_t, XIndex, alias::properties::All);
DECLARE_STRONG_TYPE(uint32_t, YIndex, alias::properties::All);

using GridIndex = std::pair<YIndex, XIndex>;

class Grid
{
    // TODO It works, but I don't like it - it is too verbose and lacks iterator support
    static constexpr uint32_t ELEMENT_SIZE {6};

    // Those values are temporal and the limited board works well in a testing stage
    static constexpr uint32_t X_ELEMENT_COUNT {SCREEN_WIDTH / ELEMENT_SIZE};
    static constexpr uint32_t Y_ELEMENT_COUNT {SCREEN_HEIGHT / ELEMENT_SIZE};

    using Storage = std::array<std::array<AtomicParticle, X_ELEMENT_COUNT>, Y_ELEMENT_COUNT>;
public:
    Grid(Vector2 const& offset_arg): offset_{offset_arg} {}
    void copy_content(Grid const& other)
    {
        *storage_ = *other.storage_;
    }

    AtomicParticle& at(YIndex const& yidx, XIndex const& xidx);
    AtomicParticle const& at(YIndex const& yidx, XIndex const& xidx) const;
    AtomicParticle& at(GridIndex const& index_pair);
    AtomicParticle const& at(GridIndex const& index_pair) const;

    XIndex height() const 
    {
        return XIndex{static_cast<uint32_t>(storage_->at(0).size())};
    }

    YIndex width() const 
    {
        return YIndex{static_cast<uint32_t>(storage_->size())};
    }

    bool valid_index(GridIndex const& idx) const
    {
        const auto [y, x] {idx};
        return x >= XIndex{0} && x < height() && y >= YIndex{0} && y < width();
    }

    void reset()
    {
        *storage_ = {};
    }

    void render() const;
    void debug_render() const;
    
    std::optional<GridIndex> position_to_index(Vector2 const& position) const;
private:
    Vector2 const offset_;
    std::unique_ptr<Storage> storage_{std::make_unique<Storage>()};
};

class PhysicalWorld
{
public:
    explicit PhysicalWorld(Vector2 const& offset): grid_{offset} {}

    void update(float const delta, std::optional<Vector2> const& position);
    void render() const;
    void debug_grid() const;
private:
    void add_water(Vector2 const& position);
    void move_particle(GridIndex const& index);

    void move_sand(GridIndex const& from);
    void move_water(GridIndex const& from);

    bool move_down(GridIndex const& from);
    bool move_left(GridIndex const& from);
    bool move_right(GridIndex const& from);
    bool move_diagonal_left(GridIndex const& from);
    bool move_diagonal_right(GridIndex const& from);

    bool move(GridIndex const& from, GridIndex const& to);

    Grid grid_;
};

