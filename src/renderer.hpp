#pragma once
#include <vector>
#include "world/entity.hpp"

namespace rendering
{

// Rendering should occur only on physical objects (for now), hence list of those should suffice.
// Partilces in the future, textures are too hard to wrap my mind around now.
void render(std::vector<world::PhysicalEntity> const& objects);

} // namespace rendering
