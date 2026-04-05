#include "../include/game.hpp"

STATE Game::update()
{
	if (current_state == MENU) {

	}
	return EXIT;
}

//Game::STATE Game::update_ai()
//{
//	if (current_state == LEVEL) {
//
//	}
//	return HANDLE;
//}

STATE Game::draw()
{
	if (current_state == MENU) {

	}
	return EXIT;
}

STATE Game::input()
{
	if (current_state == MENU) {
		// Handle menu ...
	}
	else {

	}
	return EXIT;
}

Game::Game()
{
}

Game::GameObject::GameObject(int x, int y)
{
	set_xy(x, y);
}

void Game::GameObject::set_xy(int x, int y)
{
	this->x = x;
	this->y = y;
}

int Game::GameObject::get_x()
{
	return x;
}

int Game::GameObject::get_y()
{
	return y;
}

Game::Entity::Entity(int direction) : Entity(0,0, direction)
{
}

Game::Entity::Entity(int x, int y, int direction): GameObject(x, y)
{
	set_direction(direction);
}

void Game::Entity::set_direction(int direction)
{
	switch (direction)
	{
	case WEST:
		this->direction = WEST;
		break;
	case EAST:
		this->direction = EAST;
		break;
	case SOUTH:
		this->direction = SOUTH;
		break;
	default: // NORTH by default
		this->direction = NORTH;
		break;
	}
}

void Game::Entity::set_speed(int speed)
{
	this->speed = speed;
}

int Game::Entity::get_speed() const
{
	return speed;
}

Game::Collider::Collider(int width, int height) : GameObject(0, 0), width(width), height(height)
{
}

Game::Collider::Collider(int width, int height, int x, int y) : GameObject(x, y), width(width), height(height)
{
}

bool Game::Collider::overlaps(Collider&)
{
	return false;
}

Game::Map::Map(int width, int height): width(width), height(height)
{
	this->player = new Player(0, 0);
}

Game::Player::Player(int x, int y, int direction): Entity(x, y, direction), Collider(3, 3, x, y)
{
}

void Game::Player::move()
{
}

void Game::Bullet::move()
{
}

void Game::Enemy::move()
{
}
