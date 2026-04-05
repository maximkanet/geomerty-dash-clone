#ifndef MODELS_PLAYER_HPP // include guard
#define MODELS_PLAYER_HPP

#include "game_object.hpp"

class Player : public GameObjectType {
	Vector2 velocity = { 0.0, 0.0 };
	//RectCollider* collider = new RectCollider(10, 10);

	double m_gravity = 0.1;
	bool m_grounded = false;

public:
	enum MODE {
		REGULAR,
		AIRPLANE
	};

	Player();
	~Player();

	//void set_game_mode(MODE game_mode);

	/**
	* Set the world gravity
	*/
	void set_gravity(double m_gravity);

	/**
	* Set grounded to true
	*/
	void ground();

	/**
	* Returns true if player on the ground, false otherwise
	*/
	bool grounded() const;

	/**
	* Update velocity
	*/
	void move();

	/**
	* Add jump force
	*/
	void jump(double force);

private:
	MODE game_mode = REGULAR;
};

#endif // !MODELS_PLAYER_HPP
