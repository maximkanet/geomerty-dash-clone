#include "../include/models/game_object.hpp"
#include "../include/models/player.hpp"
#include "../include/models/follow_camera.hpp"
#include "../include/models/block.hpp"
#include "../include/models/spike.hpp"

#include <algorithm>

GameObject::GameObject(const char* name): GameObject(name, 0, 0) {}

GameObject::GameObject(const char* name, const Vector2& vec) 
    : GameObject(name, 0, 0) {}

GameObject::GameObject(const char* name, double x, double y) {
    this->name = name;
    this->position = Vector2{ x, y };
}

GameObject::GameObject(GameObject&& rhs) noexcept
{
    name = rhs.name;
    position = rhs.position;
}

GameObject::GameObject(const GameObject& rhs)
{
    name = rhs.name;
    position = rhs.position;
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

Block::Block() : Block(GameObject("block:block")) {}

Block::Block(GameObject& obj): GameObject(obj)
{
    m_collider = std::make_shared<physics::RectCollider>(3.0, 3.0);
    m_collider->set_position(obj.get_position());
    auto b_test = m_collider->get_bounds();
}
Block::~Block() {}

void Block::set_position(double x, double y)
{
    position = { x, y };
    m_collider->set_position(x, y);
}

void Block::set_position(Vector2 pos)
{
    position = pos;
    m_collider->set_position(pos);
}

std::shared_ptr<physics::RectCollider> Block::get_collider() const
{
    return m_collider;
}

Spike::Spike() : GameObject("block:spike") {}
Spike::~Spike() {}

FollowCamera::FollowCamera(unsigned int w, unsigned int h) : FollowCamera(w, h, nullptr) {}

FollowCamera::FollowCamera(unsigned int w, unsigned int h, GameObject* subject)
    : GameObject("entity:camera", 0, 0), m_width(w), m_height(h), m_follows(subject) {}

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

void FollowCamera::follow(GameObject* subject) {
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
    Vector2 i_hat(1.0, 0.0);
    Vector2 j_hat(0.0, -1.0);

    // Transformed vector from argument of this method
    Vector2 t_vec = i_hat * vect.x + j_hat * vect.y;
    // The camera left top corner in world space
    Vector2 c_origin = position + Vector2((double)m_width / 2.0 * -1.0, (double)m_height / 2.0);
    // Camera position projection to 
    Vector2 t_c_pos = i_hat * c_origin.x + j_hat * c_origin.y;
    // Get value that represents coordinates in terminal space
    Vector2 projection = t_vec - t_c_pos;

    return projection;
}

Player::Player(): GameObject("entity:player") {
    m_velocity = Vector2(0.0, 0.0);
    m_collider = std::make_shared<physics::RectCollider>(3.0, 3.0);
    m_can_push_off = false;
}

Player::~Player() {
    //delete collider;
}

void Player::add_velocity(Vector2 vel)
{
    m_velocity += vel;
}

void Player::set_velocity(Vector2 vel)
{
    m_velocity = vel;
}

Vector2 Player::get_velocity() const
{
    return m_velocity;
}

void Player::ground() {
    m_can_push_off = true;
}

bool Player::grounded() const {
    return m_can_push_off;
}

void Player::move() {
    this->position += m_velocity;
    m_collider->set_position(this->position);
    m_velocity = Vector2(0, 0);
}

void Player::push_off(double force) {
    if (!m_can_push_off && m_game_mode != MODE::AIRPLANE) return;
    m_velocity += Vector2(0, force);
    if (m_can_push_off) m_can_push_off = false;
}

void Player::change_game_mode(MODE mode)
{
    m_game_mode = mode;
}

Player::MODE Player::get_game_mode() const
{
    return m_game_mode;
}

std::shared_ptr<physics::RectCollider> Player::get_collider() const
{
    return m_collider;
}
