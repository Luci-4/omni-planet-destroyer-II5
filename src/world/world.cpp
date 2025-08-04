#include "world.hpp"

namespace world
{

void World::update(float const df)
{
    physical_.update();
}

void World::render() const
{
    physical_.render();
}

} // namespace world

