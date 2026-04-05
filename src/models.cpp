#include "../include/models/game_object.hpp"
#include "../include/models/player.hpp"
#include "../include/models/follow_camera.hpp"
#include "../include/models/block.hpp"
#include "../include/models/spike.hpp"

#include <algorithm>

GameObject::GameObject(const char* name): GameObject(name, 0.0, 0.0) {}

GameObject::GameObject(const char* name, const Vector2& vec) 
    : GameObject(name, 0.0, 0.0) {}

GameObject::GameObject(const char* name, double x, double y) {
    this->name = name;
    this->position = { x, y };
}

std::string GameObject::get_name() const {
    return name;
}

std::string GameObject::get_group_only() const {
    size_t i = name.find(':');
    return (i != std::string::npos) ? name.substr(0, i) : "";
}

std::string GameObject::get_name_only() const {
    size_t i = name.find(':');
    return i != std::string::npos ? name.substr(i + 1) : name;
}

Vector2 GameObject::get_position() const
{
    return position;
}

void GameObject::set_position(double x, double y) {
    this->position.x = x;
    this->position.y = y;
}
void GameObject::set_position(Vector2 pos) {
    this->position = pos;
}

Block::Block() : GameObject("block:block") {}
Block::~Block() {}

Spike::Spike() : GameObject("block:spike") {}
Spike::~Spike() {}

FollowCamera::FollowCamera(unsigned int w, unsigned int h) : FollowCamera(w, h, nullptr) {}

FollowCamera::FollowCamera(unsigned int w, unsigned int h, std::shared_ptr<GameObject> subject)
    : GameObject("entity:camera", 0, 0), m_width(w), m_height(h) {
    
    if (subject != nullptr) this->m_follows = subject;
}

FollowCamera::~FollowCamera() {
    // Disconnect game object from camera
    m_follows = nullptr;
}

unsigned int FollowCamera::get_width() const {
    return m_width;
}

unsigned int FollowCamera::get_height() const {
    return m_height;
}

void FollowCamera::follow(std::shared_ptr<GameObject> subject) {
    if (subject == nullptr) return;
    this->m_follows = subject;
}

void FollowCamera::unfollow() {
    this->m_follows = nullptr;
}

void FollowCamera::move() {
    if (m_follows == nullptr) return;

    Vector2 p_pos = m_follows->get_position();
    unsigned int range_x = 10;
    unsigned int range_y = 4;
    double max = position.y + range_y;
    double min = position.y - range_y;
    double p = std::clamp(p_pos.y, min, max);

    // Resolve y position
    if (p == min) {
        if (std::abs(min - p_pos.y) > 0) {
            position.y -= std::abs(min - p_pos.y);
        }
    }
    else if (p == max) {
        if (p_pos.y - max > 0) {
            position.y += p_pos.y - max;
        }
    }

    // Resolve x position
    max = position.x - range_x;
    if (p_pos.x - max > 0) {
        position.x += p_pos.x - max;
    }
}

Vector2 FollowCamera::projection(const Vector2& vect) {
    Vector2 i_hat = {1.0, 0.0};
    Vector2 j_hat = {0.0, -1.0};

    // Transformed vector from argument of this method
    Vector2 t_vec = i_hat * vect.x + j_hat * vect.y;
    // Transformed camera position
    Vector2 t_pos = i_hat * position.x + j_hat * position.y;

    // Calculate world position for left top corner
    Vector2 camera_origin = t_pos - Vector2{ (double) m_width / 2, (double) m_height / 2 };
    // Get related coordinates
    Vector2 projection = t_vec - camera_origin;
    
    return projection;
}

Player::Player(): GameObject("entity:player") {}

Player::~Player() {
    //delete collider;
}

void Player::set_gravity(double g) {
    this->m_gravity = g;
}

void Player::ground() {
    // any condition ...
    m_grounded = true;
}

bool Player::grounded() const {
    return m_grounded;
}

void Player::move() {
    if(!m_grounded) this->m_velocity -= { 0.0, m_gravity };
    this->position += m_velocity;
}

void Player::jump(double force) {
    if (m_grounded /* or can add force using shard */) {
        m_velocity += Vector2(0, force);
        m_grounded = false;
    }
}