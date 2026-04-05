#include <string>
#include <iostream>
#include <sstream>
#include <vector>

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

/*
* The game class
*/
class Game {
	class GameObject {
	protected:
		int x, y;
	public:
		/*
		* Game object x, y
		*/
		explicit GameObject(int, int);

		/*
		* Set new position
		*/
		void set_xy(int, int);

		/*
		* Get x
		*/
		int get_x();

		/*
		* Get y
		*/
		int get_y();

		/*virtual void get_image() = 0;*/
		virtual std::vector<std::vector<std::string>> get_image() = 0;
	};

	class Entity : public GameObject {
	protected:
		int direction;
		int speed = 0;
		int hp;
	public:

		/*
		* Direction
		*/
		explicit Entity(int);
		/*
		* x, y, direction
		*/
		Entity(int, int, int);

		enum DIRECTION {
			NORTH = 0,
			EAST = 1,
			SOUTH = 2,
			WEST = 3
		};

		/*
		* Move entity
		*/
		virtual void move() = 0;

		/*
		* Set direction
		*/
		void set_direction(int);

		/*
		* Set speed
		*/
		void set_speed(int);

		/*
		* Get speed
		*/
		int get_speed() const;
	};

	class Collider : public GameObject {
		int width, height;
	public:
		/*
		* Construct collider using width and height
		*/
		explicit Collider(int, int);

		/*
		* Construct width, height, x, y
		*/
		Collider(int, int, int, int);

		/*
		* Check overlaps
		*/
		bool overlaps(Collider&);
	};

	class Bullet : public Entity, private Collider {
		int damage;
	public:
		std::vector<std::vector<std::string>> get_image() override {
			switch (direction)
			{
			case NORTH | SOUTH:
				return {
					{BACKGROUND_COLOR(23)},
					{BACKGROUND_COLOR(23)},
				};
			case EAST | WEST:
				return { BACKGROUND_COLOR(23), BACKGROUND_COLOR(23) };
			}
			return {};
		}

		void move() override;
	};

	class Player : public Entity, private Collider {

	public:
		explicit Player(int, int, int = NORTH);
		/*
		* Spawn bullet
		*/
		Bullet* fire();

		std::vector<std::vector<std::string>> get_image() override {
			switch (direction)
			{
			case NORTH:
				return {
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(34), BACKGROUND_COLOR(23)},
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(34), BACKGROUND_COLOR(23)},
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(23), BACKGROUND_COLOR(23)},
				};
			case EAST:
				return {
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(23), BACKGROUND_COLOR(23)},
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(34), BACKGROUND_COLOR(34)},
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(23), BACKGROUND_COLOR(23)},
				};
			case SOUTH:
				return {
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(23), BACKGROUND_COLOR(23)},
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(34), BACKGROUND_COLOR(23)},
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(34), BACKGROUND_COLOR(23)},
				};
			case WEST:
				return {
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(23), BACKGROUND_COLOR(23)},
					{BACKGROUND_COLOR(34), BACKGROUND_COLOR(34), BACKGROUND_COLOR(23)},
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(23), BACKGROUND_COLOR(23)},
				};
			default:
				break;
			}
			return {};
		}

		void move() override;
	};

	class Enemy : public Entity, protected Collider {
	public:
		/*
		* Enemy brain neurons
		*/
		void think();

		/*
		* Enemy move
		*/
		void move() override;
	};

	class Block : public GameObject, protected Collider {
	public:
		std::vector<std::vector<std::string>> get_image() override {
			return {
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(34), BACKGROUND_COLOR(23)},
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(34), BACKGROUND_COLOR(23)},
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(23), BACKGROUND_COLOR(23)},
			};
		}
	};

	class Water : public Block {
	public:
		std::vector<std::vector<std::string>> get_image() override {
			return {
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(34), BACKGROUND_COLOR(23)},
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(34), BACKGROUND_COLOR(23)},
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(23), BACKGROUND_COLOR(23)},
			};
		}
	};

	class Brick : public Block {
	public:
		std::vector<std::vector<std::string>> get_image() override {
			return {
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(34), BACKGROUND_COLOR(23)},
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(34), BACKGROUND_COLOR(23)},
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(23), BACKGROUND_COLOR(23)},
			};
		}
	};

	class Flag : public Block {
	public:
		std::vector<std::vector<std::string>> get_image() override {
			return {
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(34), BACKGROUND_COLOR(23)},
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(34), BACKGROUND_COLOR(23)},
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(23), BACKGROUND_COLOR(23)},
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(23), BACKGROUND_COLOR(23)},
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(23), BACKGROUND_COLOR(23)},
			};
		}
	};

	class ProtectedBrick : public Block {
	public:
		std::vector<std::vector<std::string>> get_image() override {

			return {
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(34), BACKGROUND_COLOR(23)},
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(34), BACKGROUND_COLOR(23)},
					{BACKGROUND_COLOR(23), BACKGROUND_COLOR(23), BACKGROUND_COLOR(23)},
			};
		}
	};

	/*
	* The map class
	*/
	class Map {
		std::vector<Entity> entities;
		std::vector<Block> blocks;
		int width, height;
		Player* player = nullptr;
	public:
		/*
		* Create map by `width` and `height`
		*/
		explicit Map(int, int);

		Player& get_player();
		std::vector<Entity>& get_entities();
		std::vector<Block>& get_blocks();
		int get_width();
		int get_height();
	};
	/*Map& get_map();
	void generate_random_map();
	void load_map(std::string);*/
public:
	Game();

	/*
	* Update menu and level
	*/
	STATE update();

	/*
	* Update entities
	*/
	//STATE update_ai();

	/*
	* Draw interface and level
	*/
	STATE draw();

	/*
	* Handle input
	*/
	STATE input();
	//void update_entites();
private:
	Map* map = new Map(200, 200);
	STATE current_state = EXIT;
	std::vector<int> pressed_keys;
};