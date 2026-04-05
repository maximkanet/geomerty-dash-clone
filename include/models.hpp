#include "vector2.hpp"
#include "collision.hpp"
#include <string>
#include <vector>
/**
 * Game object naming convetions
 * name Gameobject as <type>:<name>.
 * For example: entity:player, item:magic_stick, block:wall ...
 */
/**
 * Base game object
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

	/**
	 * Get object name
	 */
	std::string get_name() const;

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

class FollowCamera : public GameObject {
	GameObject* game_object = nullptr;
	double width, height;
public:
	FollowCamera(double w, double h);
	FollowCamera(double w, double h, GameObject* subject);
	~FollowCamera();

	void set_width(double w);
	void set_height(double h);
	double get_width() const;
	double get_height() const;

	/**
	* Follow the game object
	*/
	void follow(GameObject* subject);

	/**
	* Unfollow game object from the camera
	*/
	void unfollow();

	/*
	* Update camera
	*/
	void update();

	/**
	* Project the vector to screen
	*/
	Vector2 projection(const Vector2& vect);
};

class Player : public GameObject {
	Vector2 velocity = { 0.0, 0.0 };
	bool grounded = false;
	RectCollider* collider = new RectCollider(10, 10);
public:
	enum MODE {
		REGULAR,
		AIRPLANE
	};

	Player();
	~Player();

	//void set_game_mode(MODE game_mode);

	/**
	* Set grounded to true
	*/
	void ground();

	/**
	* Returns true if player on the ground, false otherwise
	*/
	bool on_the_ground() const;

	/**
	* Update velocity
	*/
	void update();

	/**
	* Add jump force
	*/
	void jump(double force);

	/**
	* Add velocity to position
	*/
	void move();

private:
	MODE game_mode = REGULAR;
};

class Block : public GameObject {
	RectCollider* collider = new RectCollider(10, 10);
};

class Strike : public GameObject {
	RectCollider* collider = new RectCollider(5, 10);
};
