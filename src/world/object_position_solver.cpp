#include "object_position_solver.hpp"
#include "constants.hpp"
#include <raylib.h>
#include <spdlog/spdlog.h>

namespace world
{

ObjectPositionSolver::ObjectPositionSolver()
{
    auto world_def {b2DefaultWorldDef()};
    world_def.gravity.y = 10.0f;
    world_handle_ = b2CreateWorld(&world_def);
}

ObjectPositionSolver::~ObjectPositionSolver()
{
    b2DestroyWorld(world_handle_);
}

void ObjectPositionSolver::initalize()
{
    b2BodyDef box_body_def {b2DefaultBodyDef()};
    box_body_def.position.y = -10.f;
    b2BodyId box_id = b2CreateBody(world_handle_, &box_body_def);
    b2ShapeDef shape = b2DefaultShapeDef();
    b2Polygon ground_box = b2MakeBox(10.f, 5.f);
    b2CreatePolygonShape(box_id, &shape, &ground_box);
    entities_.emplace_back(box_id);

    b2BodyDef dyn_body {b2DefaultBodyDef()};
    dyn_body.type = b2_dynamicBody;
    dyn_body.position.y = -120.f;
    b2BodyId dynamic_id = b2CreateBody(world_handle_, &dyn_body);
    b2ShapeDef dyn_shape = b2DefaultShapeDef();
    b2Polygon flying_box {b2MakeBox(20.f, 10.f)};
    b2CreatePolygonShape(dynamic_id, &dyn_shape, &flying_box);
    entities_.emplace_back(dynamic_id);
}

void ObjectPositionSolver::update()
{
    constexpr int SOLVER_SUBSTEPS {4};
    b2World_Step(world_handle_, constants::TIME_STEP, SOLVER_SUBSTEPS);
}

void ObjectPositionSolver::render() const
{
    for (auto& entity : entities_)
    {
        b2Transform transform {b2Body_GetTransform(entity.handle)};
        b2ShapeId shapeArray[1];
        b2Body_GetShapes(entity.handle, shapeArray, 1);
        auto polygon = b2Shape_GetPolygon(shapeArray[0]);
        for (int i {}; i < polygon.count; ++i)
        {
            int next_idx {i + 1 == polygon.count ? 0 : i + 1};

            b2Vec2 current_vert = b2TransformPoint(transform, polygon.vertices[i]);
            b2Vec2 next_vert = b2TransformPoint(transform, polygon.vertices[next_idx]);
            DrawLineV({current_vert.x, current_vert.y}, {next_vert.x, next_vert.y}, BLUE);
            
        }
    }
}

} // namespace world

