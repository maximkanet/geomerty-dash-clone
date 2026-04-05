#include "../include/game.hpp"

Game::Game() {}
Game::~Game(){}

void Game::load_assets(std::string from_dir)
{
	std::vector<std::string> asset_names = {
		ASSET_PLAYER,
		ASSET_BLOCK,
		ASSET_SPIKE
	};

	for (const auto& name : asset_names) {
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

void Game::load_levels(std::string levels_dir, std::string meta_file_path)
{
	// ...
}

std::shared_ptr<Game::Level> Game::get_level() const
{
	if (m_levels_iterator == m_levels.cend()) return nullptr;
	return std::make_shared<Game::Level>(*m_levels_iterator);
}

void Game::load_player_data(std::string path)
{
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

void Game::Level::load()
{
	m_loaded = true;
}

void Game::Level::unload()
{
	m_loaded = false;
}

bool Game::Level::loaded() const
{
	return this->m_loaded;
}

void Game::Level::save(std::string dist)
{
}

unsigned int Game::Level::get_attempts_number() const
{
	return this->m_attempts_number;
}

void Game::Level::next_attempt()
{
	m_attempts_number++;
	// TODO reload level
}

std::shared_ptr<FollowCamera> Game::Level::get_camera() const
{
	return this->m_camera_ptr;
}

void Game::Level::apply_camera(std::shared_ptr<FollowCamera> camera_ptr)
{
	m_camera_ptr = camera_ptr;
	m_camera_ptr->follow(m_player_ptr.get());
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

std::vector<GameObjectType> Game::Level::get_environment() const
{
	return m_game_objects;
}

void Game::prev_level()
{
	if (!has_prev_level()) return;
	m_levels_iterator--;
}

void Game::next_level()
{
	if (!has_next_level()) return;
	m_levels_iterator++;
}

bool Game::has_next_level()
{
	if (m_levels.empty()) return false;
	return std::next(m_levels_iterator) != m_levels.end();
}

bool Game::has_prev_level()
{
	if (m_levels.empty()) return false;
	return std::prev(m_levels_iterator) != m_levels.end();
}

bool Game::has_levels() const
{
	return !m_levels.empty();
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
	return std::make_unique<FollowCamera>(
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
