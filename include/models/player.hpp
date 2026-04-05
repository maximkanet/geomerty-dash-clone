#ifndef MODELS_PLAYER_HPP // include guard
#define MODELS_PLAYER_HPP

#include <memory>
#include "game_object.hpp"
#include "../physics/rect_collider.hpp"

class Player : public GameObject {
	Vector2 m_velocity;
	std::shared_ptr<physics::RectCollider> m_collider;
	bool m_can_push_off;

public:
	enum MODE {
		REGULAR,
		AIRPLANE
	};

	Player();
	~Player();

	//void set_game_mode(MODE game_mode);

	/**
	* Add velocity
	*/
	void add_velocity(Vector2 vel);

	/**
	* Set player velocity
	*/
	void set_velocity(Vector2 vel);

	/**
	* Get player velocity
	*/
	Vector2 get_velocity() const;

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
	* Add push force for player
	*/
	void push_off(double force);

	/**
	* Change game mode
	*/
	void change_game_mode(MODE mode);

	/**
	* Get game mode
	*/
	MODE get_game_mode() const;

	/**
	* Get player collider
	*/
	std::shared_ptr<physics::RectCollider> get_collider() const;

private:
	MODE m_game_mode = REGULAR;
};

#endif // !MODELS_PLAYER_HPP
