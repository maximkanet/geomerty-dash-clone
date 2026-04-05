#include "vector2.hpp"
#include <string>

/**
 * Base game object
 */
class GameObject {
	/**
	 * The object name
	 */
	std::string name;
protected:
	/**
	 * The object world position
	 */
	Vector2 world_pos;

public:
	GameObject(const char* name);

	/**
	 * Get object name
	 */
	std::string get_name() const;

	/**
	 * Get world positon
	 */
	Vector2 get_world_pos() const;

	/**
	 * Set world positon
	 */
	void set_world_pos(float x, float y);

	/**
	 * Set world position
	 */
	void set_world_pos(Vector2 pos);
};

/**
 * Class represents movable entity
 */
class Entity : public GameObject {
protected:
	/**
	 * Speed by x axis and y axis
	 */
	Vector2 speed;

	/**
	 * Normal as it shows where the object is directed
	 */
	Vector2 direction;

	/**
	 * The object mass
	 */
	float mass = 0;
public:
	Entity(const char* name, float mass);
	Entity(const char* name, float world_x, float world_y);
	Entity(const char* name, float world_x, float world_y, float mass);

	/**
	 * Get speed of object
	 */
	Vector2 get_speed() const;

	/**
	 * Get mass of the object
	 */
	float get_mass() const;

	/**
	 * Move object
	 */
	virtual void move(long delta_time) = 0;

	/**
	 * Reduce (decrease) speed
	 */
	void decelerate(float x, float y);

	/**
	 * Increase speed
	 */
	void accelerate(float x, float y);
};

/**
 * The projectile class
 */
class Projectile: public Entity {
	float damage;
public:
	Projectile(const char* name, float damage);

	/**
	 * Get projectile damage
	 */
	float get_damage() const;

    /**
     * Handle move
     */
    void move(long delta_time);
};

/**
 * Weapon class
 */
class Weapon {
	float projectile_damage;
	long cool_down;
public:
	Weapon(float damage, long cool_down);

	/**
	 * Make projectile based on weapon
	 */
	virtual Projectile* fire() = 0;

	/**
	 * Weapon prepared to fire
	 */
	bool prepared();
};

// Maybe remove
class Hands: public Weapon {
public:
	Projectile* fire();
};

// Maybe remove
class MagicStick: public Weapon {
public:
	Projectile* fire();
};

// class Inventory {
// 	std::vector<Item*> items;
// public:
// 	bool full() const;
// 	bool empty() const;
// 	void add(std::string id, int count);
// };

/**
 * Player class
 */
class Player : public Entity {
	// Inventory inventory;
	// Weapon* current_weapon_ptr = nullptr;
public:
    Player();
	// Player(Inventory inv, world_pos, hp);
	// Player(float speed);

	void move(long delta_time);
};