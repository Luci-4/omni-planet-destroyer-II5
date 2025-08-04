#pragma once
#include <vector>
#include <box2d/box2d.h>
#include "entity.hpp"

namespace world
{

class ObjectPositionSolver
{
public:
    ObjectPositionSolver();
    ~ObjectPositionSolver();
    void initalize();
    void update();
    void render() const;
private:
    std::vector<PhysicalEntity> entities_;
	b2WorldId world_handle_;
};

} // namespace world
 
