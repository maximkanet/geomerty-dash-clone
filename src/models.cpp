#include "../include/models.hpp"
#define WORLD_GRAVITY 9.8f

GameObject::GameObject(const char* name) {
    this->name = name;
}

std::string GameObject::get_name() const {
    return name;
}

Vector2 GameObject::get_world_pos() const
{
    return world_pos;
}

void GameObject::set_world_pos(float x, float y) {
    this->world_pos.x = x;
    this->world_pos.y = y;
}
void GameObject::set_world_pos(Vector2 pos) {
    this->world_pos = pos;
}

Entity::Entity(const char* name, float mass) : Entity(name, 0, 0, mass) {}
Entity::Entity(const char* name, float world_x, float world_y) : Entity(name, world_x, world_y, 0) {}
Entity::Entity(const char* name, float x, float y, float mass) : GameObject(name) {
    // Mass will not be negative
    // Add exception if mass is negative
    this->mass = mass;
    this->set_world_pos(x, y);
}

Vector2 Entity::get_speed() const {
    return this->speed;
}

float Entity::get_mass() const {
    return mass;
}

void Entity::decelerate(float x, float y) {
    this->speed -= {x, y};
}

void Entity::accelerate(float x, float y) {
    this->speed += {x, y};
}

Projectile::Projectile(const char* name, float damage) : Entity(name, 10.0f) {
    this->damage = damage;
}

float Projectile::get_damage() const {
    return damage;
}

void Projectile::move(long delta_time) {
    // move projectile
    double delta = (double) delta_time / 1000000000L;
    float new_x = world_pos.x + speed.x * (float) delta;
    float new_y = world_pos.y + speed.y * (float) delta - (WORLD_GRAVITY * (float) delta * (float) delta) / 2;
    world_pos.x = new_x;
    world_pos.y = new_y;
}

Weapon::Weapon(float damage, long cool_down) {
    this->projectile_damage = damage;
    this->cool_down = cool_down;
}

bool Weapon::prepared() {
    return false;
}

Player::Player() : Entity("player", 10) {
    // nothing ...
}

void Player::move(long delta_time) {
    // Move player ...
}