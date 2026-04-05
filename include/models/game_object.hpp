#ifndef MODELS_GAME_OBJECT_HPP
#define MODELS_GAME_OBJECT_HPP

#include <string>

#include "../vector2.hpp"

/**
* Base game object.
* 
* Naming conventions.
* GameObject must have follows name structure: <grounp>:<name>
* For instance: entity:player, block:base_block
*/
class GameObject {
	/**
	 * The object name
	 */
	std::string name;
protected:
	/**
	 * The object world position
	 */
	Vector2 position;

public:
	GameObject(const char* name);
	GameObject(const char* name, const Vector2& vec);
	GameObject(const char* name, double x, double y);

	GameObject(GameObject&& rhs) noexcept;
	GameObject(const GameObject& rhs);

	/**
	 * Get object name
	 */
	std::string get_name() const;

	/**
	* Get object group only
	*/
	std::string get_group_only() const;

	/**
	* Get object name only
	*/
	std::string get_name_only() const;

	/**
	 * Get world positon
	 */
	Vector2 get_position() const;

	/**
	 * Set world positon
	 */
	void set_position(double x, double y);

	/**
	 * Set world position
	 */
	void set_position(Vector2 pos);
};

#endif // !MODELS_GAME_OBJECT_HPP
