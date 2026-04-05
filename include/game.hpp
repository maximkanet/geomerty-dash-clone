#ifndef GAME_HPP // include gueard
#define GAME_HPP

#include <vector>
#include <thread>
#include <string>
#include <map>
#include <list>
#include <mutex>
#include <condition_variable>

#include "renderer/renderer.hpp"
#include "models/player.hpp"
#include "models/follow_camera.hpp"
#include "models/block.hpp"
#include "models/spike.hpp"

// Asset extension
#define ASSET_EXT ".asset"

// Asset names
#define ASSET_PLAYER "player"
#define ASSET_BLOCK "block"
#define ASSET_SPIKE "spike"

#define ASSET_MENU_LEFT_ARROW_TRANSPARENT "left_arrow"
#define ASSET_MENU_LEFT_ARROW "left_arrow"
#define ASSET_MENU_RIGHT_ARROW_TRANSPARENT "right_arrow"
#define ASSET_MENU_RIGHT_ARROW "right_arrow"

/**
* The game class
*/
class Game {

	/**
	* Class represents the signal that was sent by the game
	*/
	class Signal {
	public:
		enum SignalType {
			NONE,
			EXIT
		};
	};

	/**
	* Class represents the scene name of the game
	*/
	class Scene {
	public:
		enum SceneName {
			NONE, LEVEL, MENU
		};
	};

	struct LoadConfig {
		std::string from;
		std::streampos offset;
	};

	/**
	* Just a level wrapper without update logic or render logic
	*/
	struct Level {
		std::string m_title;
		std::string m_difficulty;
		bool m_completed;

		LoadConfig m_load_config;

		int m_current_attempt;
		Vector2 m_spawn_point;

		std::vector<GameObject> m_game_objects;

		Player* m_player;
		FollowCamera* m_camera;

		/**
		* Level status.
		* Will be true if game objects were loaded,
		* false if they unloaded / not loaded yet
		*/
		bool m_loaded = false;

		/**
		* Create new level intance
		*/
		Level(std::string name, std::string diff, bool state);

		///**
		//* Setup level. Configure camera, set position for player.
		//*/
		//void setup();

		/**
		* Configure the level
		*/
		void configure(std::string load_from, std::streampos cursor_offset);

		/**
		* Add object to environment
		*/
		void add_object(GameObject& ref);
	};

	std::map<std::string, std::shared_ptr<Image>> m_assets;

	Scene::SceneName m_current_scene = Scene::NONE;
	Signal::SignalType m_current_signal = Signal::NONE;

	std::list<Level> m_levels;
	std::list<Level>::iterator m_levels_iterator;

	TerminalRenderer m_renderer;
	Player m_player;

	std::mutex m_mtx;
	std::condition_variable m_cvar;

	/**
	* Render the game
	*/
	void render();

	/**
	* Update the game
	*/
	void update();

	/**
	* Handle game input
	*/
	void input(int ch);

	/**
	* Render menu
	*/
	void render_menu(Frame* prame_ptr);

	/**
	* Render level
	*/
	void render_level(Frame* prame_ptr);

	/**
	* Handle input for level
	*/
	void handle_input_for_level(int ch);

	/**
	* Handle input for menu
	*/
	void handle_input_for_menu(int ch);

	/**
	* Increase level iterator
	*/
	void next_level();

	/**
	* Decreace level iterator
	*/
	void prev_level();

	/**
	* Returns true if level iterator has next item false otherwise
	*/
	bool has_next_level();

	/**
	* Returns true if level iterator has previous item false otherwise
	*/
	bool has_prev_level();

	/**
	* Load current level
	*/
	void load_current_level();

	/**
	* Unload current level
	*/
	void unload_current_level();

	/**
	* Reload the level
	*/
	void next_level_attempt();

public:

	/**
	* Create a new game
	*/
	Game(int width, int height);
	~Game();

	/**
	* Load assets from directory
	*/
	void load_assets(std::string from_dir);

	/**
	* Load levels using data about levels from meta file
	*/
	void load_levels(std::string data_dir, std::string meta_file_path);

	/**
	* Prepare game for running
	*/
	void init();

	/**
	* Run the game
	*/
	void run();
};

#endif // !GAME_HPP