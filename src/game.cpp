#include "../include/game.hpp"
#include "../include/models/block.hpp"
#include "../include/models/spike.hpp"
#include <fstream>
#include "../include/physics/physics.hpp"

Game::Game(int width, int height) {
	//m_error_stream = std::cout;

	if (width < 0 || height < 0) {
		// Critical error
		throw std::exception("Width and height must be positive values");
	}

	m_renderer = TerminalRenderer(width, height);
}
Game::~Game(){
	/*if (!m_error_messages.empty()) {
		this->print_exceptions(m_error_stream);
	}*/
}

void Game::load_assets(std::string from_dir)
{
	const std::vector<std::string> assets = {
		ASSET_PLAYER,
		ASSET_BLOCK,
		ASSET_SPIKE,
		ASSET_MENU_LEFT_ARROW,
		ASSET_MENU_LEFT_ARROW_TRANSPARENT,
		ASSET_MENU_RIGHT_ARROW,
		ASSET_MENU_RIGHT_ARROW_TRANSPARENT
	};

	for (const auto& name : assets) {
		std::string img_path = from_dir + "/";
		img_path += name + ASSET_EXT;
		try {
			m_assets[name] = std::make_shared<Image>(img_path);
		}
		catch (...) {
			// push exception message to game exceptions
			/*std::string e_msg = "[Game::load_assets] ";
			e_msg += "Asset not loaded: ";
			e_msg += img_path;
			m_error_messages.push_back(e_msg);*/
		}
	}
}

//std::shared_ptr<Image> Game::get_asset(std::string name) const
//{
//	auto it = m_assets.find(name);
//	if (it == m_assets.end()) return nullptr;
//	return it->second;
//}

void Game::load_levels(std::string data_dir, std::string meta_file_path)
{
	// open meta file
	std::ifstream f_in(meta_file_path);

	if (f_in.fail()) {
		// log error
		//m_error_messages.push_back("Levels meta file cannot open");
		throw std::exception("Levels meta file cannot open");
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
			//m_error_messages.push_back("Error to open level: " + l_path_to_level);
			continue;
		}

		// Get level name
		std::getline(f_in, l_name);
		// Get level difficulty
		std::getline(f_in, l_difficulty);
		// Get current stream position
		std::streampos head_ends_at = f_in.tellg();

		f_in.close();

		// Create level
		Game::Level l(l_name, l_difficulty, l.second);

		l.configure(l_path_to_level, head_ends_at);

		m_levels.push_back(l);
	}

	// Set levels iterator to start position
	m_levels_iterator = m_levels.begin();
}

Game::Level::Level(std::string name, std::string diff, bool is_completed)
{
	m_title = name;
	m_difficulty = diff;
	m_completed = is_completed;
	m_camera = nullptr;
	m_current_attempt = 0;
	m_player = nullptr;
}

void Game::Level::configure(std::string load_from, std::streampos cursor_offset)
{
	m_load_config.from = load_from;
	m_load_config.offset = cursor_offset;
}

void Game::Level::add_object(GameObject& ref)
{
	m_game_objects.push_back(ref);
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

void Game::load_current_level()
{
	auto& l = m_levels_iterator;
	// Using path to level open the level file
	std::ifstream f_in;

	f_in.open(l->m_load_config.from, std::ios::in | std::ios::binary);

	if (f_in.fail()) {
		// log message
		return;
	}

	// move the cursor to the data container
	f_in.seekg(l->m_load_config.offset);

	// Read spawn point
	f_in >> l->m_spawn_point.x;
	f_in >> l->m_spawn_point.y;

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
			l->add_object(s);
		}
		else if (obj_name == "block:block") {
			Block b;
			b.set_position(pos);
			l->add_object(b);
		}
	}

	f_in.close();

	m_player.set_position(l->m_spawn_point);

	l->m_player = &m_player;
	l->m_camera = new FollowCamera(m_renderer.get_width(), m_renderer.get_height(), &m_player);

	m_levels_iterator->m_loaded = true;
}

void Game::unload_current_level()
{
	auto& l = m_levels_iterator;
	l->m_current_attempt = 0;
	l->m_game_objects.clear();
	l->m_camera->unfollow();
	delete l->m_camera;
	l->m_camera = nullptr;
	m_levels_iterator->m_loaded = false;
}

void Game::next_level_attempt()
{
	auto& l = m_levels_iterator;
	l->m_current_attempt++;
	m_player.set_position(l->m_spawn_point);
	m_player.set_velocity({ 0.0, 0.0 });
	l->m_camera->set_position(l->m_spawn_point);
}

//
//bool Game::has_levels() const
//{
//	return !m_levels.empty();
//}

//std::shared_ptr<TerminalRenderer> Game::get_renderer() const
//{
//	return m_renderer_ptr;
//}

//void Game::apply_renderer(TerminalRenderer& r_ptr)
//{
//	this->m_renderer = r_ptr;
//}

//void Game::apply_renderer(unsigned int width, unsigned int height)
//{
//	this->m_renderer = std::make_shared<TerminalRenderer>(width, height);
//}

//std::shared_ptr<FollowCamera> Game::make_level_camera()
//{
//	return std::make_shared<FollowCamera>(
//		m_renderer->get_width(), m_renderer->get_height());
//}

void Game::render_menu(Frame* frame) {

	if (m_levels.empty()) {
		frame->set_text(0, 0, "Levels not found");
		return;
	}

	unsigned int left_button_pos_x = 0;
	unsigned int right_button_pos_x = frame->get_width() - 2u;
	unsigned int buttons_y_axis = frame->get_height() / 2 - 2u;

	// show the left button
	frame->draw_image(left_button_pos_x, buttons_y_axis,
		*m_assets[this->has_prev_level() ? ASSET_MENU_LEFT_ARROW : ASSET_MENU_LEFT_ARROW_TRANSPARENT]);
	// show the right button
	frame->draw_image(right_button_pos_x, buttons_y_axis,
		*m_assets[this->has_next_level() ? ASSET_MENU_RIGHT_ARROW : ASSET_MENU_RIGHT_ARROW_TRANSPARENT]);

	// render level container
	std::string level_name = m_levels_iterator->m_title;
	//Game::Level::Dificulty level_d = c_level->get_dificulty();
	//c_level->get_record();

	//unsigned int block_width = 10, block_height = 10;
	int text_pos_x = (frame->get_width() / 2) - ((unsigned int)level_name.size() / 2);
	frame->set_text(text_pos_x, frame->get_height() / 2, level_name);
}

void Game::render_level(Frame* frame) {
	// Prepare objects for level
	//std::lock_guard<std::mutex> lock(m_mtx);
	FollowCamera* camera_ptr = m_levels_iterator->m_camera;
	auto& env_objs = m_levels_iterator->m_game_objects;

	// Draw ground
	Vector2 ground_screen_pos = camera_ptr->projection({ camera_ptr->get_position().x - (int) camera_ptr->get_width() / 2, 0.0 });
	frame->rect(ground_screen_pos.x, ground_screen_pos.y, camera_ptr->get_width(), 1, '@', color::hex(DEFAULT_BACKGROUND_COLOR), color::hex(0x606c38));

	Vector2 origin_proj = camera_ptr->projection({ 0.0, 0.0 });
	frame->rect(origin_proj.x, origin_proj.y, 1, 1, '*', color::hex(DEFAULT_BACKGROUND_COLOR), color::hex(0x606c38));

	// The lambda function for drawing sprites if on screen
	auto draw_obj = [this, &camera_ptr, &frame](GameObject& obj) -> void {
		Image& asset = *m_assets[obj.get_name_only()];
		Vector2 proj = camera_ptr->projection(obj.get_position());

		// Get left and rigth corner coordinates
		Vector2 top_left = proj - Vector2(asset.get_width() / 2, asset.get_height() / 2);

		// Draw image
		frame->draw_image((int)top_left.x, (int)top_left.y, asset);
	};

	// Draw environment
	for (auto& obj : env_objs) {
		draw_obj(obj);
	}

	// Draw player
	draw_obj(m_player);

	std::stringstream ss;

	ss << "Attempt " << m_levels_iterator->m_current_attempt;

	// Draw attemps
	Vector2 att_lable_pos = m_levels_iterator->m_spawn_point + Vector2{ 0.0, 10.0 };
	Vector2 proj = camera_ptr->projection(att_lable_pos);
	frame->set_text(proj.x, proj.y, ss.str());

	// Draw debug info
	ss.str(std::string());

	ss << "Player at: [" << m_player.get_position().x;
	ss << ", " << m_player.get_position().y << "]";
	ss << '\n';
	ss << "Camera at: [";
	ss << camera_ptr->get_position().x << ", ";
	ss << camera_ptr->get_position().y << "]";
	ss << '\n';

	auto p_bounds = m_player.get_collider()->get_bounds();

	ss << "Player bounds: \n";
	ss << "Left top: (" << p_bounds[0].x << ", " << p_bounds[0].y << ")\n";
	ss << "Right top: (" << p_bounds[1].x << ", " << p_bounds[1].y << ")\n";
	ss << "Right bottom: (" << p_bounds[2].x << ", " << p_bounds[2].y << ")\n";
	ss << "Left bottom: (" << p_bounds[3].x << ", " << p_bounds[3].y << ")\n";

	frame->set_text(0, 0, ss.str());
}

void Game::handle_input_for_level(int ch)
{
	std::lock_guard<std::mutex> l_guard(m_mtx);
	auto& l = m_levels_iterator;
	if (ch == 'q') {
		// Exit from level
		unload_current_level();
		m_current_scene = Game::Scene::MENU;
	}
	else if (ch == 'r') {
		// reload level
		next_level_attempt();
	}
	else if (ch == ' ') {
		// Jump button
		// Process player jump
		m_player.push_off(6.0);
	}
	else if (ch == 'o') {
		m_player.add_velocity({ 0, 1 });
	}
	else if (ch == 'l') {
		m_player.add_velocity({ 0, -1 });
	}
	else if (ch == ',') {
		m_player.add_velocity({ -1, 0 });
	}
	else if (ch == '.') {
		m_player.add_velocity({ 1, 0 });
	}

	//m_cvar.notify_one();
}

void Game::handle_input_for_menu(int ch)
{
	std::lock_guard<std::mutex> lock(m_mtx);
	if (ch == 'q') {
		// Exit from game
		m_current_signal = Game::Signal::EXIT;
	}
	else if (ch == '>' || ch == '.') {
		// scroll right level list
		next_level();
	}
	else if (ch == '<' || ch == ',') {
		// Scroll left level list
		prev_level();
	}
	else if (ch == 'r') {
		// Run map
		load_current_level();
		m_current_scene = Game::Scene::LEVEL;
	}

	//m_cvar.notify_one();
}

void Game::init()
{
	m_levels_iterator = m_levels.begin();
	m_current_scene = Game::Scene::MENU;
}

void Game::run()
{	
	// Main input loop
	while (m_current_signal != Game::Signal::EXIT)
	{
		// Render game
		render();

		// Wait for input
		int ch = std::cin.get();

		// Handle input
		input(ch);

		// Check collisions & move player
		update();
	}
}

void Game::render()
{
	std::lock_guard<std::mutex> l(m_mtx);
	Frame* frame = m_renderer.new_frame();

	if (m_current_scene == Game::Scene::LEVEL) {
		render_level(frame);
	}
	else if (m_current_scene == Game::Scene::MENU) {
		render_menu(frame);
	}

	m_renderer.render();
}

void Game::update()
{
	std::lock_guard<std::mutex> lock(m_mtx);
	m_player.add_velocity(Vector2(0, -1)); // Apply gravity
	m_player.move();

	//m_cvar.notify_one();

	// Calculate collisions

	auto& env = m_levels_iterator->m_game_objects;
	bool must_die = false;
	Vector2 intersection;

	auto boundaries = m_player.get_collider()->get_bounds();
	Vector2 bottom_boundary = boundaries[3];
	Vector2 top_ground_boundary = { 0.0, 0.5 };
	if (top_ground_boundary.y - bottom_boundary.y >= 0) {
		m_player.ground();
		m_player.add_velocity({ 0.0, top_ground_boundary.y - bottom_boundary.y });
		m_player.move();
	}

	for (auto& o : env) {
		if (o.get_name() != "block:block") continue;

		Block b = static_cast<Block>(o);

		intersection = physics::compute_collision(*m_player.get_collider(), *b.get_collider());

		if (intersection == Vector2(0, 0)) continue;

		// TODO if a_max - b_min == 0 collision detected?

		Vector2 normal = b.get_position() - m_player.get_position();

		if (intersection.x >= intersection.y) {
			// This means that player overlaps object
			// on the top or bottom

			if (normal.y <= 0) {
				// move on top
				m_player.ground();
				m_player.add_velocity(Vector2{ 0, intersection.y });
			}
			else if (normal.y > 0) {
				// move on bottom
				m_player.add_velocity(Vector2{ 0, -intersection.y });
			}
		}
		else {

			must_die = true;

			if (normal.x > 0) {
				// Move left
				m_player.add_velocity(Vector2{ -intersection.x, 0 });
			}
			else if (normal.x <= 0) {
				// Move right
				m_player.add_velocity(Vector2{ intersection.x, 0 });
			}

			break;
		}

		// Move if collision detected
		m_player.move();
		//m_cvar.notify_all();
	}

	if (must_die) {
		next_level_attempt();
		//m_cvar.notify_all();
	}
	auto c = m_levels_iterator->m_camera;
	if (c != nullptr) c->move();
	//m_cvar.notify_all();
}

void Game::input(int ch)
{
	if (m_current_scene == Game::Scene::LEVEL) {
		handle_input_for_level(ch);
	}
	else if (m_current_scene == Game::Scene::MENU) {
		handle_input_for_menu(ch);
	}
}

//void Game::print_exceptions(std::ostream& o)
//{
//	if (m_error_messages.empty()) return;
//	o << "\033[38:2::";
//	o << 0xD9 << ":" << 0x04 << ":" << 0x29 << "m"; // red color
//	o << "Exceptions detected:\n";
//	o << "\033[0m";
//	for (auto& msg : m_error_messages) {
//		o << msg << '\n';
//	}
//}

//std::mutex& Game::get_mutex()
//{
//	return m_mtx;
//}
//
//std::condition_variable& Game::get_condition_variable()
//{
//	return m_cvar;
//}
