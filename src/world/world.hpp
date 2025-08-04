#pragma once
#include "object_position_solver.hpp"
#include "failing_sand_simulator.hpp"

namespace world 
{
class World
{
public:
    World(): failing_sand_{Vector2{0.f, 0.f}} 
    {
        physical_.initalize();
    }

    void update(float const df);
    void render() const;
private:
    ObjectPositionSolver physical_;
    FailingSandSimulator failing_sand_;  
};

} // namespace world

