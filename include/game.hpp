#ifndef GAME_HPP // include gueard
#define GAME_HPP

#include <vector>
#include <thread>
#include <string>
#include <map>

#include "renderer/renderer.hpp"
#include "models/player.hpp"
#include "models/follow_camera.hpp"

// Asset extension
#define ASSET_EXT ".asset"

// Asset names
#define ASSET_PLAYER "player"
#define ASSET_BLOCK "block"
#define ASSET_SPIKE "spike"

#define ASSET_MENU_LEFT_ARROW_TRANSPARENT ""
#define ASSET_MENU_LEFT_ARROW ""
#define ASSET_MENU_RIGHT_ARROW_TRANSPARENT ""
#define ASSET_MENU_RIGHT_ARROW ""

/**
* The game class
*/
class Game {
public:
	Game();
	~Game();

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

	/**
	* Class represents level
	*/
	class Level {
		/**
		* The name of the level
		*/
		std::string m_name;

		/**
		* ========= Level metadata =========
		*/
		unsigned int m_attempts_number = 0;
		std::string m_difficulty = "normal";
		Vector2* m_record_point = nullptr;

		/**
		* Level objects
		*/
		std::vector<GameObjectType> m_game_objects;

		/**
		* Level special objects
		*/
		std::shared_ptr<Player> m_player_ptr;
		std::shared_ptr<FollowCamera> m_camera_ptr;

		/**
		* Level status. 
		* Will be true if game objects were loaded, 
		* false if they unloaded / not loaded yet
		*/
		bool m_loaded = false;

	public:
		/**
		* Create new level intance
		*/
		Level();
		~Level();

		/**
		* Get level name
		*/
		std::string get_name() const;

		/**
		* Load full level data, means data about game objects
		*/
		void load();

		/**
		* Clear level game objects data
		*/
		void unload();

		/**
		* Returns true if this level was loaded false otherwise
		*/
		bool loaded() const;

		/**
		* Save level progress
		*/
		void save(std::string dist);

		/**
		* Get attempts number
		*/
		unsigned int get_attempts_number() const;

		/**
		* Reload level
		*/
		void next_attempt();

		/**
		* Get camera
		*/
		std::shared_ptr<FollowCamera> get_camera() const;

		/**
		* Apply the camera
		*/
		void apply_camera(std::shared_ptr<FollowCamera> camera_ptr);

		/**
		* Get player
		*/
		std::shared_ptr<Player> get_player() const;

		/**
		* Spawn player on the specific point on the map
		*/
		void spawn_player(Vector2 pos, std::shared_ptr<Player> player);

		/**
		* Get environment
		*/
		std::vector<GameObjectType> get_environment() const;
	};

	/**
	* Load assets from directory
	*/
	void load_assets(std::string from_dir);

	/**
	* Get asset pointer
	*/
	std::shared_ptr<Image> get_asset(std::string name) const;

	/**
	* Load levels using data about levels from meta file
	*/
	void load_levels(std::string levels_dir, std::string meta_file_path);

	/**
	* Get current loaded level
	*/
	std::shared_ptr<Level> get_level() const;

	/**
	* Load player data
	*/
	void load_player_data(std::string path);

	/**
	* Get player
	*/
	std::shared_ptr<Player> get_player() const;

	/**
	* Get current scene
	*/
	Scene::SceneName get_current_scene() const;

	/**
	* Change current scene
	*/
	void change_scene(Scene::SceneName scene_name);

	/**
	* Retuns true if current signal equals signal from argument, false otherwise
	*/
	bool check_signal(Signal::SignalType signal) const;

	/**
	* Make new signal
	*/
	void make_signal(Signal::SignalType signal);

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
	* Returns true if levels non-empty
	*/
	bool has_levels() const;

	/**
	* Get terminal renderer
	*/
	std::shared_ptr<TerminalRenderer> get_renderer() const;

	/**
	* Apply renderer exists
	*/
	void apply_renderer(std::shared_ptr<TerminalRenderer> r_ptr);

	/**
	* Create renderer and apply to itself.
	* Returns created renderer
	*/
	void apply_renderer(unsigned int width, unsigned int height);

	/**
	* Using terminal renderer data, make follow camera
	*/
	std::shared_ptr<FollowCamera> make_level_camera();

	/**
	* Render the game
	*/
	void render();

	/**
	* Print exceptions
	*/
	void print_exceptions(std::ostream& o);

private:
	std::map<std::string, std::shared_ptr<Image>> m_assets;
	Scene::SceneName m_current_scene = Scene::NONE;
	Signal::SignalType m_current_signal = Signal::NONE;

	std::vector<Level> m_levels;
	std::vector<Level>::const_iterator m_levels_iterator = m_levels.end();

	std::shared_ptr<TerminalRenderer> m_renderer_ptr;
	std::shared_ptr<Player> m_player_ptr;

	/**
	* Error messages. Messages from exceptions
	*/
	std::vector<std::string> m_error_messages;
};

#endif // !GAME_HPP