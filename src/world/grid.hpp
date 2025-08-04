#pragma once
#include <array>
#include <raylib.h>
#include <memory>
#include <optional>
#include "constants.hpp"
#include "strong_alias.hpp"

DECLARE_STRONG_TYPE(uint32_t, XIndex, alias::properties::All);
DECLARE_STRONG_TYPE(uint32_t, YIndex, alias::properties::All);

enum class ElementType : uint8_t
{
    Empty,
    Water,
    Stone,
    Sand
};

inline Color element_color(ElementType type)
{
    switch (type)
    {
        case ElementType::Empty: return BLANK;
        case ElementType::Water: return BLUE;
        case ElementType::Sand: return YELLOW;
        case ElementType::Stone: return DARKGRAY;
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

using GridIndex = std::pair<YIndex, XIndex>;

class Grid
{
    // TODO This class works, but I don't like it - it is too verbose and lacks iterator support
    static constexpr uint32_t ELEMENT_SIZE {5};

    // Those values are temporal and the limited board works well in a testing stage
    static constexpr uint32_t X_ELEMENT_COUNT {constants::SCREEN_WIDTH / ELEMENT_SIZE};
    static constexpr uint32_t Y_ELEMENT_COUNT {constants::SCREEN_HEIGHT / ELEMENT_SIZE};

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
