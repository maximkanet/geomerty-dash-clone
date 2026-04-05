#ifndef MODELS_FOLLOW_CAMERA_HPP
#define MODELS_FOLLOW_CAMERA_HPP

#include "game_object.hpp"
#include <memory>

class FollowCamera : public GameObject {
	std::shared_ptr<GameObject> m_follows = nullptr;
	unsigned int m_width, m_height;
public:
	/**
	* Create new camera with w - width and h - height
	*/
	FollowCamera(unsigned int w, unsigned int h);

	/**
	* Create new camera with w - width and h - height and follow game object
	*/
	FollowCamera(unsigned int w, unsigned int h, std::shared_ptr<GameObject> subject);

	~FollowCamera();
	
	/**
	* Get camera width
	*/
	unsigned int get_width() const;

	/**
	* Get camera height
	*/
	unsigned int get_height() const;

	/**
	* Follow the game object
	*/
	void follow(std::shared_ptr<GameObject> subject);

	/**
	* Unfollow game object from the camera
	*/
	void unfollow();

	/*
	* Update camera position
	*/
	void move();

	/**
	* Project the vector to screen
	*/
	Vector2 projection(const Vector2& vect);
};

#endif // !MODELS_FOLLOW_CAMERA_HPP