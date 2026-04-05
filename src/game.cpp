#include "../include/game.hpp"
#include "../include/models/block.hpp"
#include "../include/models/spike.hpp"
#include <fstream>

Game::Game() {}
Game::~Game(){}

void Game::load_assets(std::string from_dir, std::vector<std::string>& assets)
{
	for (const auto& name : assets) {
		std::string img_path = from_dir + "/";
		img_path += name + ASSET_EXT;
		try {
			m_assets[name] = std::make_shared<Image>(img_path);
		}
		catch (...) {
			// push exception message to game exceptions
			std::string e_msg = "[Game::load_assets] ";
			e_msg += "Asset not loaded: ";
			e_msg += img_path;
			m_error_messages.push_back(e_msg);
		}
	}
}

std::shared_ptr<Image> Game::get_asset(std::string name) const
{
	auto it = m_assets.find(name);
	if (it == m_assets.end()) return nullptr;
	return it->second;
}

void Game::load_levels(std::string data_dir, std::string meta_file_path)
{
	// open meta file
	std::ifstream f_in;
	f_in.open(meta_file_path, std::ios::in);

	if (f_in.fail()) {
		// log error
		m_error_messages.push_back("Levels meta file cannot open");
		return;
	}

	std::vector<std::pair<std::string, bool>> level_names;
	std::string t_str;

	// Get levels info
	while (!f_in.eof()) {
		std::string name;
		bool state = 0;
		
		f_in >> name >> state;
		if (name.empty()) break;
		level_names.push_back(std::make_pair(name, state));
	}

	f_in.close();

	// process levels
	for (const auto& l : level_names) {

		std::string l_name;
		std::string l_difficulty;
		bool l_state = l.second;
		std::string l_path_to_level = data_dir + "/levels/" + l.first;
		
		// Process level title
		f_in.open(l_path_to_level, std::ios::in | std::ios::binary);

		if (f_in.fail()) {
			// log error open level
			m_error_messages.push_back("Error to open level: " + l_path_to_level);
			continue;
		}

		// Get level name
		std::getline(f_in, l_name);
		// Get level difficulty
		std::getline(f_in, l_difficulty);
		// Get head ends
		std::streampos head_ends_at = f_in.tellg();

		f_in.close();

		// Create level
		Game::Level l;

		l.m_name = l_name;
		l.m_difficulty = l_difficulty;
		l.m_path_to_level = l_path_to_level;
		l.m_head_ends_at = head_ends_at;
		l.m_is_completed = l_state;
		l.m_player_ptr = this->m_player_ptr;

		m_levels.push_back(l);
	}
}

std::list<Game::Level>::iterator Game::get_level() const
{
	return m_levels_iterator;
}

void Game::load_player_data(std::string path)
{
	throw std::exception("Game::load_player_data was not implemented!");
	m_player_ptr = std::make_shared<Player>();
}

std::shared_ptr<Player> Game::get_player() const
{
	return m_player_ptr;
}

Game::Scene::SceneName Game::get_current_scene() const
{
	return m_current_scene;
}

void Game::change_scene(Scene::SceneName scene_name)
{
	this->m_current_scene = scene_name;
}

bool Game::check_signal(Signal::SignalType signal) const
{
	return m_current_signal == signal;
}

void Game::make_signal(Signal::SignalType signal)
{
	this->m_current_signal = signal;
}

Game::Level::Level()
{
}

Game::Level::~Level()
{
}

std::string Game::Level::get_name() const
{
	return m_name;
}

Vector2 Game::Level::get_spawn_point() const
{
	return m_spawn_point;
}

void Game::Level::load()
{
	// Using path to level open the level file
	std::ifstream f_in;

	f_in.open(m_path_to_level, std::ios::in | std::ios::binary);

	if (f_in.fail()) {
		// log message
		return;
	}

	// move the cursor to the data container
	f_in.seekg(m_head_ends_at);

	// Read spawn point
	f_in >> m_spawn_point.x;
	f_in >> m_spawn_point.y;

	size_t count_objects = 0;
	// Read number of game objects
	f_in >> count_objects;

	// Read game objects
	for (size_t i = 0; i < count_objects; i++)
	{
		std::string obj_name;
		Vector2 pos;

		f_in >> obj_name;
		f_in >> pos.x >> pos.y;

		if (obj_name == "block:spike") {
			Spike s;
			s.set_position(pos);
			m_game_objects.push_back(s);
		}
		else if (obj_name == "block:block") {
			Block b;
			b.set_position(pos);
			m_game_objects.push_back(b);
		}
	}

	f_in.close();

	m_loaded = true;
}

void Game::Level::unload()
{
	m_attempts_number = 0;
	m_game_objects.clear();
	m_camera_ptr->unfollow();
	m_loaded = false;
}

bool Game::Level::loaded() const
{
	return this->m_loaded;
}

void Game::Level::setup()
{
	m_player_ptr->set_position(m_spawn_point);
	m_camera_ptr->follow(m_player_ptr);
}

void Game::Level::save(std::string dist)
{
	throw std::exception("Game::Level::save method was not implemented");
}

unsigned int Game::Level::get_attempts_number() const
{
	return this->m_attempts_number;
}

void Game::Level::next_attempt()
{
	m_attempts_number++;
	m_player_ptr->set_position(m_spawn_point);
	m_player_ptr->add_velocity(m_player_ptr->get_velocity().inverted());
	m_camera_ptr->set_position(m_spawn_point);
}

std::shared_ptr<FollowCamera> Game::Level::get_camera() const
{
	return this->m_camera_ptr;
}

void Game::Level::apply_camera(std::shared_ptr<FollowCamera> camera_ptr)
{
	m_camera_ptr = camera_ptr;
	m_camera_ptr->follow(m_player_ptr);
}

std::shared_ptr<Player> Game::Level::get_player() const
{
	return m_player_ptr;
}

void Game::Level::spawn_player(Vector2 pos, std::shared_ptr<Player> player)
{
	this->m_player_ptr = player;
	this->m_player_ptr->set_position(pos);
}

std::vector<GameObject> Game::Level::get_environment() const
{
	return m_game_objects;
}

void Game::prev_level()
{
	if (!has_prev_level()) return;
	m_levels_iterator = std::prev(m_levels_iterator);
}

void Game::next_level()
{
	if (!has_next_level()) return;
	m_levels_iterator = std::next(m_levels_iterator);
}

bool Game::has_next_level()
{
	return m_levels_iterator != std::prev(m_levels.end());
}

bool Game::has_prev_level()
{
	return m_levels_iterator != m_levels.begin();
}

bool Game::has_levels() const
{
	return !m_levels.empty();
}

void Game::init_levels_iterator()
{
	this->m_levels_iterator = m_levels.begin();
}

std::shared_ptr<TerminalRenderer> Game::get_renderer() const
{
	return m_renderer_ptr;
}

void Game::apply_renderer(std::shared_ptr<TerminalRenderer> r_ptr)
{
	this->m_renderer_ptr = r_ptr;
}

void Game::apply_renderer(unsigned int width, unsigned int height)
{
	this->m_renderer_ptr = std::make_shared<TerminalRenderer>(width, height);
}

std::shared_ptr<FollowCamera> Game::make_level_camera()
{
	return std::make_shared<FollowCamera>(
		m_renderer_ptr->get_width(), m_renderer_ptr->get_height());
}

void Game::render()
{
	m_renderer_ptr->render();
}

void Game::print_exceptions(std::ostream& o)
{
	if (m_error_messages.empty()) return;
	o << "\033[38:2::";
	o << 0xD9 << ":" << 0x04 << ":" << 0x29 << "m"; // red color
	o << "Exceptions detected:\n";
	o << "\033[0m";
	for (auto& msg : m_error_messages) {
		o << msg << '\n';
	}
}
