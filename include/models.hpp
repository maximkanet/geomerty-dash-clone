#include "vector2.hpp"
#include <string>
#include <vector>
/**
 * Game object naming convetions
 * name Gameobject as <type>:<name>.
 * For example: entity:player, item:magic_stick, block:wall ...
 */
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
	Vector2 position;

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
	void set_position(float x, float y);

	/**
	 * Set world position
	 */
	void set_position(Vector2 pos);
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
 * Damage-able interface
 */
class Damagable {
protected:
	float max_hp;
	float health_points;
	bool dead = false;
public:
	Damagable(float max_hp);
	Damagable(float hp, float max_hp);

	/**
	 * Reduce object health points
	 */
	virtual void damage(float points) = 0;

	/**
	 * Add health points to object 
	 */
	virtual void heal(float points) = 0;

	/**
	 * Revitalize object
	 */
	void revitalize(float hp, float max_hp = 100);

	/**
	 * Returns true if object is dead false otherwise
	 */
	bool is_dead() const;

	/**
	 * Returns health points
	 */
	float get_hp() const;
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

class Item : public GameObject {
	int amount;
	std::string display_name;
	bool stackable = false;
public:
	Item(const char* name, const char* display_name, bool stackable);
	Item(const char* name, const char* display_name, bool stackable, int count);

	/**
	 * Get number of items in stack.
	 * If item is not stackable then function returns 1
	 */
	int count() const;

	/**
	 * Get display name
	 */
	std::string get_display_name() const;

	/**
	 * Set display name
	 */
	void set_display_name(const char* name);

	// void set_stackable(bool is_able);

	/**
	 * Returns true if item is stackable false otherwise
	 */
	bool is_stackable() const;

	/**
	 * Create a new object with the specified amount.
	 * If object is not stackable than function will return
	 * pointer to this item
	 */
	Item* get(int count);

	/**
	 * Add items
	 */
	void put(int count);
};

/**
 * Weapon class
 */
class Weapon : private Item {
	float projectile_damage;
	long cool_down;
public:
	Weapon(const char* name, const char* display_name, float damage, long cool_down);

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

class Inventory {
	std::vector<int> items;
	const int max_items;
public:
	bool full() const;
	bool empty() const;
	void add(std::string id, int count);
};

class PlayerInventory {
	Weapon* current_weapon;
	std::vector<int> weapons;
	std::vector<int>::iterator c_weapon;
	// Shield* current_shield;
public:
	Weapon* get_weapon() const;
	void add_item();
};

class ChestInventory {};

/**
 * Player class
 */
class Player : public Entity, public Damagable {
	// Inventory inventory;
	// Weapon* current_weapon_ptr = nullptr;
public:
    Player();
	// Player(Inventory inv, world_pos, hp);
	// Player(float speed);

	/**
	 * Move player
	 */
	void move(long delta_time);

	/**
	 * Damage player
	 */
	void damage(float points);

	/**
	 * Heal player
	 */
	void heal(float points);

	/**
	 * Use weapon
	 */
	Projectile* shoot();

	// /**
	//  * Activate shield
	//  */
	// Shield* shield();

	/**
	 * Get inventory
	 */
	Inventory* get_invetory() const;
};

class Chest: public GameObject {
	std::vector<int> items;
	const int max_items;
public:
	Chest(int max_items);
	Chest(int max_items, std::vector<int> items);
};

class GeneratorPart : public GameObject {
public:
	GeneratorPart(const char* name);
};

/**
 * The main goal of the level.
 * 
 * Found all parts of the generator and run it
 */
class Generator : public GameObject {
protected:
	std::vector<GeneratorPart*> parts;
	bool running = false;
public:
	Generator(const char* name);

	virtual void run() = 0;

	bool is_running() const;
};