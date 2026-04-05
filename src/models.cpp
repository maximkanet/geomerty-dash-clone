#include "../include/models.hpp"
#define WORLD_GRAVITY 0.1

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

FollowCamera::FollowCamera(double w, double h) : FollowCamera(w, h, nullptr) {}

FollowCamera::FollowCamera(double w, double h, GameObject* subject) : GameObject("camera", 0, 0) {
    if (subject != nullptr) {
        this->game_object = subject;
    }
    this->set_width(w);
    this->set_height(h);
}

FollowCamera::~FollowCamera() {
    // Disconnect game object from camera
    game_object = nullptr;
}

void FollowCamera::set_width(double w) {
    if (w < 0) throw std::exception("Camera width will not be negative");
    this->width = w;
}
void FollowCamera::set_height(double h) {
    if (h < 0) throw std::exception("Camera height will not be negative");
    this->height = h;
}

double FollowCamera::get_width() const {
    return width;
}

double FollowCamera::get_height() const {
    return height;
}

void FollowCamera::follow(GameObject* subject) {
    if (subject == nullptr) return;
    this->game_object = subject;
}

void FollowCamera::unfollow() {
    if (game_object == nullptr) return;
    game_object = nullptr;
}

void FollowCamera::update() {
    if (game_object == nullptr) return;
    this->position = game_object->get_position();
}

Vector2 FollowCamera::projection(const Vector2& vect) {
    Vector2 i_hat = {1.0, 0.0};
    Vector2 j_hat = {0.0, -1.0};
    // Calculate world position for left top corner
    Vector2 left_top_corner = this->position - Vector2{ width / 2, height / 2 };
    // Get related coordinates
    Vector2 projection = vect - left_top_corner;
    
    return i_hat * projection.x + j_hat * projection.y;
}

Player::Player(): GameObject("player") {}

Player::~Player() {
    delete collider;
}

void Player::ground() {
    // any condition ...
    grounded = true;
}

bool Player::on_the_ground() const {
    return grounded;
}

void Player::update() {
    if(!grounded) this->velocity -= { 0.0, WORLD_GRAVITY };
}

void Player::jump(double force) {
    if (grounded /* or can add force using shard */) {
        velocity += Vector2(0, force);
        grounded = false;
    }
}

void Player::move() {
    this->position += velocity;
    this->collider->set_position(this->position);
}