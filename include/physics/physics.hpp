#ifndef PHYSICS_PHYSICS_HPP
#define PHYSICS_PHYSICS_HPP

#include "rect_collider.hpp"
#include "../vector2.hpp"

namespace physics {

	/**
	* Resolve the collision and return vector which have shortest intersection 
	* value by one of axis
	*/
	Vector2 compute_collision(RectCollider& lhs, RectCollider& rhs);
}

#endif // !PHYSICS_PHYSICS_HPP
