#include "../include/models/game_object.hpp"
#include "../include/models/player.hpp"
#include "../include/models/follow_camera.hpp"

GameObjectType::GameObjectType(const char* name): GameObjectType(name, 0.0, 0.0) {}

GameObjectType::GameObjectType(const char* name, const Vector2& vec) 
    : GameObjectType(name, 0.0, 0.0) {}

GameObjectType::GameObjectType(const char* name, double x, double y) {
    this->name = name;
    this->position = { x, y };
}

std::string GameObjectType::get_name() const {
    return name;
}

std::string GameObjectType::get_group_only() const {
    size_t i = name.find(':');
    return (i != std::string::npos) ? name.substr(0, i) : "";
}

std::string GameObjectType::get_name_only() const {
    size_t i = name.find(':');
    return i != std::string::npos ? name.substr(i + 1) : name;
}

Vector2 GameObjectType::get_position() const
{
    return position;
}

void GameObjectType::set_position(double x, double y) {
    this->position.x = x;
    this->position.y = y;
}
void GameObjectType::set_position(Vector2 pos) {
    this->position = pos;
}

FollowCamera::FollowCamera(unsigned int w, unsigned int h) : FollowCamera(w, h, nullptr) {}

FollowCamera::FollowCamera(unsigned int w, unsigned int h, GameObjectType* subject) 
    : GameObjectType("entity:camera", 0, 0), m_width(w), m_height(h) {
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

void FollowCamera::follow(GameObjectType* subject) {
    if (subject == nullptr) return;
    this->m_follows = subject;
}

void FollowCamera::unfollow() {
    this->m_follows = nullptr;
}

void FollowCamera::move() {
    if (m_follows == nullptr) return;
    this->position = m_follows->get_position();
}

Vector2 FollowCamera::projection(const Vector2& vect) {
    Vector2 i_hat = {1.0, 0.0};
    Vector2 j_hat = {0.0, -1.0};
    // Calculate world position for left top corner
    Vector2 left_top_corner = this->position - Vector2{ (double) m_width / 2, (double) m_height / 2 };
    // Get related coordinates
    Vector2 projection = vect - left_top_corner;
    
    return i_hat * projection.x + j_hat * projection.y;
}

Player::Player(): GameObjectType("entity:player") {}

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
    if(!m_grounded) this->velocity -= { 0.0, m_gravity };
    this->position += velocity;
}

void Player::jump(double force) {
    if (m_grounded /* or can add force using shard */) {
        velocity += Vector2(0, force);
        m_grounded = false;
    }
}