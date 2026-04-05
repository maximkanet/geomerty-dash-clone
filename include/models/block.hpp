#ifndef MODELS_BLOCK_HPP
#define MODELS_BLOCK_HPP

#include <memory>
#include "game_object.hpp"
#include "../physics/rect_collider.hpp"

class Block : public GameObject {
	std::shared_ptr<physics::RectCollider> m_collider = std::make_shared<physics::RectCollider>(3, 3);
public:
	Block();
	Block(GameObject& obj);
	// Block(GameObject&& obj);
	// Block(const GameObject& obj);
	~Block();

	/**
	 * Set world positon
	 */
	void set_position(double x, double y);

	/**
	 * Set world position
	 */
	void set_position(Vector2 pos);

	/**
	* Get block collider
	*/
	std::shared_ptr<physics::RectCollider> get_collider() const;
};

#endif // !MODELS_BLOCK_HPP
