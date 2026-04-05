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
    return position;
}

void GameObject::set_position(float x, float y) {
    this->position.x = x;
    this->position.y = y;
}
void GameObject::set_position(Vector2 pos) {
    this->position = pos;
}

Entity::Entity(const char* name, float mass) : Entity(name, 0, 0, mass) {}
Entity::Entity(const char* name, float world_x, float world_y) : Entity(name, world_x, world_y, 0) {}
Entity::Entity(const char* name, float x, float y, float mass) : GameObject(name) {
    // Mass will not be negative
    // Add exception if mass is negative
    this->mass = mass;
    this->set_position(x, y);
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

Damagable::Damagable(float max_hp): Damagable(max_hp, max_hp) {
    // nothing ...
}

Damagable::Damagable(float hp, float max_hp) {
    this->max_hp = max_hp;
    this->health_points = hp;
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
    float new_x = position.x + speed.x * (float) delta;
    float new_y = position.y + speed.y * (float) delta - (WORLD_GRAVITY * (float) delta * (float) delta) / 2;
    position.x = new_x;
    position.y = new_y;
}

Item::Item(const char* name, const char* display_name, bool stackable)
 :Item(name, display_name, stackable, 1) {
    // Nothing ...
}

Item::Item(const char* name, const char* display_name, bool stackable, int count)
  : GameObject(name), display_name(display_name), stackable(stackable), amount(count) {
    // nothing ...
}

Weapon::Weapon(const char* name, const char* display_name, float damage, long cool_down): Item(name, display_name, false) {
    this->projectile_damage = damage;
    this->cool_down = cool_down;
}

bool Weapon::prepared() {
    return false;
}

Player::Player() : Entity("player", 10), Damagable(100.0f) {
    // nothing ...
}

void Player::move(long delta_time) {
    // Move player ...
}

void Player::damage(float points) {
    // nothing ...
}

void Player::heal(float points) {
    // nothing ...
}