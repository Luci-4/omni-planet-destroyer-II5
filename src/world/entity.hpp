#pragma once
#include <box2d/box2d.h>

namespace world
{

struct PhysicalEntity
{
    b2BodyId handle;
    b2Polygon body_polygon() const
    {
        b2ShapeId shape;
        b2Body_GetShapes(handle, &shape, 1);
        return b2Shape_GetPolygon(shape);
    }
};

} // namespace world

