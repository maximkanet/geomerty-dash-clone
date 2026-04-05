#include <string>
#include <iostream>
#include <sstream>
#include <vector>
#include "vector2.hpp"
#include "input_manager.hpp"

#define ANSI_CLEAR  "\x1B[2J\x1B[H" 
#define ANSI_COLOR_RESET "\x1B[m"

/*
* Get color using number between 0 and 256
*/
#define COLOR (n) "\x1B[38:5:" #n "m" ANSI_COLOR_RESET

/*
* Get background color using number between 0 and 256
*/
#define BACKGROUND_COLOR(n) "\x1B[48:5:" #n "m" ANSI_COLOR_RESET
// #define BACKGROUND_COLOR(n, c) "\x1B[48:5:" #n "m" c ANSI_COLOR_RESET

enum STATE {
	EXIT = -1,
	HANDLE = 0,
	MENU = 1,
	LEVEL = 2
};

/**
* The game class
*/
class Game {
private:
	/**
	* Base game object class
	*/
	class GameObject {
	protected:
		/**
		 * Game object name
		 */
		std::string name;

		/**
		 * Game object world position
		 */
		Vector2 world_pos;
	public:
		/**
		* Game object x, y
		*/
		explicit GameObject(const char* name, float x, float y);

		/**
		* Set new position
		*/
		void set_xy(float x, float y);

		/**
		* Get world x
		*/
		float get_x();

		/**
		* Get world y
		*/
		float get_y();

		/**
		 * Get object name
		 */
		std::string get_name() const;
	};

	/**
	* Collider class
	*/
	class Collider: public GameObject {
	protected:
		int width, height;
	public:
		/**
		* Construct collider using width and height
		*/
		explicit Collider(int w, int h);

		/**
		* Construct width, height, x, y
		*/
		Collider(int w, int h, int x, int y);

		/**
		* Check overlaps
		*/
		bool overlaps(const Collider& other);
	};

	/**
	* Entity class
	*/
	class Entity: public GameObject {
	protected:
		/**
		* Entity direction
		*/
		Vector2 direction;

		/**
		* The direction scalar
		*/
		int speed = 0;

		/*
		* Health points
		*/
		int hp;

		/**
		* Entity collider (optional, defines in contructor)
		*/
		Collider* collider = nullptr;

	public:
		explicit Entity(int hp);

		enum DIRECTION {
			NORTH = 0,
			EAST = 1,
			SOUTH = 2,
			WEST = 3
		};

		/**
		* Move entity
		*/
		virtual void move() = 0;

		/**
		* Set direction using enum DIRECTION
		*/
		void set_direction(int direction);

		/**
		* Set direction as a vector2
		*/
		void set_direction(int x, int y);

		/**
		* Set speed
		*/
		void set_speed(int);

		/**
		* Get speed
		*/
		int get_speed() const;

		/**
		* Get health points
		*/
		int get_hp();

		/**
		* Checks if entities have collided
		*/
		bool collide_with(const Collider& other);
	};

	/**
	* Bullet class
	*/
	class Bullet: public Entity {
	protected:
		int damage;
	public:
		Bullet(int damage);

		/**
		* Get damage
		*/
		void get_damage();
		void move() override;
	};

	/**
	* Player class
	*/
	class Player: public Entity {
	public:
		/**
		* Spawn bullet
		*/
		Bullet* fire();

		void move() override;
	};

	/**
	* Enemy class
	*/
	class Enemy: public Entity {
	protected:
		std::vector<Vector2> path_to_flag;
	public:
		/**
		* Enemy brain neurons
		*/
		void think();

		/**
		* Enemy move
		*/
		void move() override;
	};

	/**
	* Block class
	*/
	class Block: public GameObject {
	protected:
		float resistance = 1.0;
		Collider* collider = nullptr;
	public:
		/**
		* Get collider
		*/
		Collider* get_collider();

		/**
		* Checks if entities have collided
		*/
		bool collide_with(const Collider& collider);
	};

	/**
	* Water class
	*/
	class Water: public Block {

	};

	/**
	* Brick class
	*/
	class Brick: public Block {

	};

	/**
	* Flag class
	*/
	class Flag: public Block {

	};

	/**
	* Protected brick class
	*/
	class ProtectedBrick: public Block {

	};

	template<typename _EntityType>
	class Spawner {
	protected:
		int count = 0;
		Vector2 spawn_point;
	public:
		explicit Spawner(float x, float y, int count);
		explicit Spawner(Vector2 point, int count);
		
		/**
		 * Returns the number of remaining objects
		 */
		int remains();

		/**
		 * Returns pointer to new entity
		 */
		_EntityType* spawn();
	};

	/**
	* Map class
	*/
	class Map {
	protected:
		std::vector<Entity> entities;
		std::vector<Block> blocks;
		int width, height;
		Player* player = nullptr;
	public:
		/**
		* Create map by `width` and `height`
		*/
		explicit Map(int w, int h);

		Player& get_player();
		std::vector<Entity>& get_entities();
		std::vector<Block>& get_blocks();
		int get_width();
		int get_height();

		/**
		 * Get player map posititon
		 */
		void get_player_pos();
	};

public:
	Game();

	void run();

	/**
	* Load the map.
	* To check loading status using the `get_state` method
	*/
	Map* load_map(const std::string& path_to_file);

	/**
	* Load the map
	* To check loading status using the `get_state` method
	*/
	Map* load_map(const char* path_to_file);

	/**
	 * Get loaded map
	 */
	Map* get_map();

	/**
	* Get game state
	*/
	int get_state();

	// void on_event(int state, void* callback);

	/**
	* Get exception if detected.
	* Use this method combined with `get_state` 
	* (it will return the error (negative) code)
	*/
	std::exception get_exeption();

	/**
	* Get input manager
	*/
	InputManager* get_input_manager() const;

	/**
	 * Update level events, collisions
	 */
	void update(long now);

	/**
	 * Update enemies
	 */
	void update_ai(long now);

	/**
	 * Draw game level
	 */
	void draw(long now);

	/**
	 * Handle level input
	 */
	void input();

private:
	// InputManager inputManager;

	/**
	* Thrown exception. 
	* If the application throws an exception that indicates the state, 
	* you can get it using the `get_exception` method
	*/
	std::exception thrown_exception;

	/**
	* Game map
	*/
	Map* map = nullptr;

	/**
	* -1: Game throw exception (error)
	*  0: Game (level) completed
	*  1: Game run
	*  2: Game pause
	*  3: Map loading
	*  4: Prepared
	*/
	int state = 0;
};