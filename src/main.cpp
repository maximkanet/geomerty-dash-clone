#include "../include/game.hpp"
#include "../include/renderer/renderer.hpp"
#include "../include/terminal.hpp"
#include "../include/physics/physics.hpp";
#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <mutex>
#include <condition_variable>

/**
* Returns true if x and y in their ranges false otherwise
*/
static bool on_screen(int x, int y, int min_x, int max_x, int min_y, int max_y) {
    return x >= min_x && x < max_y && y >= min_y && y < max_y;
}

/**
 * Recognized options:
 * - `--help` - show information about this program
 * - `--window-size=[SIZEXY]` - set window size. For example `--window-size=1920x1080` 
 */
int main(int argc, char* argv[]) {
    
    if (argc > 1 && std::string(argv[1]) == "--help") {
        std::cout << "Help information:\n\tHello help!\n" << std::flush;
        return 0;
    }

    terminal::raw(true);
    terminal::alternate_screen(true);
    terminal::display_cursor(false);
    auto win_size = terminal::get_win_size();

    //size_t f_width = 209, f_height = 51;

    std::vector<std::string> asset_names = {
        ASSET_PLAYER,
        ASSET_BLOCK,
        ASSET_SPIKE,
        ASSET_MENU_LEFT_ARROW,
        ASSET_MENU_LEFT_ARROW_TRANSPARENT,
        ASSET_MENU_RIGHT_ARROW,
        ASSET_MENU_RIGHT_ARROW_TRANSPARENT
    };

    std::shared_ptr<TerminalRenderer> r = std::make_shared<TerminalRenderer>(win_size.first, win_size.second);
    std::shared_ptr<Game> game = std::make_shared<Game>();

    game->apply_renderer(r);
    game->load_assets("assets", asset_names);
    game->load_levels("data", "data/levels.meta");
    game->init_levels_iterator();
    game->change_scene(Game::Scene::MENU);

    std::mutex mtx;
    std::condition_variable cvar;
    std::condition_variable cvar_collisions;

    // Render thread
    std::thread render([&mtx, &cvar, &game]() {
        while (!game->check_signal(Game::Signal::EXIT)) {

            auto frame = game->get_renderer()->new_frame();

            if (game->get_current_scene() == Game::Scene::LEVEL) {
                auto level_ptr = game->get_level();
                // Prepare objects for level
                std::shared_ptr<FollowCamera> camera_ptr = level_ptr->get_camera();

                std::vector<GameObject> env_ptr = level_ptr->get_environment();
                std::shared_ptr<Player> player = level_ptr->get_player();

                // Draw ground
                Vector2 ground_screen_pos = camera_ptr->projection({ camera_ptr->get_position().x - camera_ptr->get_width() / 2, 0.0});
                frame->rect((unsigned int)ground_screen_pos.x, (unsigned int)ground_screen_pos.y, camera_ptr->get_width(), 1, '@',color::hex(DEFAULT_BACKGROUND_COLOR), color::hex(0x606c38));

                // The lambda function for drawing sprites if on screen
                auto draw_obj = [&game, &camera_ptr, &frame](GameObject& obj) -> void {
                    std::shared_ptr<Image> asset = game->get_asset(obj.get_name_only());
                    Vector2 proj = camera_ptr->projection(obj.get_position());

                    // Get left and rigth corner coordinates
                    int top_left_x = (int)proj.x - asset->get_width() / 2;
                    int top_left_y = (int)proj.y - asset->get_height() / 2;
                    int bottom_right_x = (int)proj.x + asset->get_width() / 2;
                    int bottom_right_y = (int)proj.y + asset->get_height() / 2;

                    // Check if both corner NOT on screen
                    /*if (!on_screen(top_left_x, top_left_y, 0, frame->get_width(), 0, frame->get_height()) &&
                        !on_screen(bottom_right_x, bottom_right_y, 0, frame->get_width(), 0, frame->get_height()))
                        return;*/

                    // Draw image
                    frame->draw_image((unsigned int)top_left_x, (unsigned int)top_left_y, asset);
                };

                // Draw environment
                for (auto& obj : env_ptr) {
                    draw_obj(obj);
                }

                // Draw player
                draw_obj(*player);

                // Draw attemps
                std::string att_lable = "Attempt ";
                att_lable += std::to_string(level_ptr->get_attempts_number());
                Vector2 att_lable_pos = level_ptr->get_spawn_point();
                att_lable_pos.y += 10;
                Vector2 proj = camera_ptr->projection(att_lable_pos);
                frame->set_text((unsigned int)proj.x, (unsigned int)proj.y, att_lable);

                // Draw debug info
                std::string t_player_at = "Player at: [";
                t_player_at += std::to_string(player->get_position().x) + ", ";
                t_player_at += std::to_string(player->get_position().y) + "]";
                frame->set_text(0, 0, t_player_at);

                auto p_bounds = game->get_player()->get_collider()->get_bounds();

                std::string bounds_info = "Player bounds: \n";
                bounds_info += "Left top: (" + std::to_string(p_bounds[0].x) + ", " + std::to_string(p_bounds[0].y) + ")\n";
                bounds_info += "Right top: (" + std::to_string(p_bounds[1].x) + ", " + std::to_string(p_bounds[1].y) + ")\n";
                bounds_info += "Right bottom: (" + std::to_string(p_bounds[2].x) + ", " + std::to_string(p_bounds[2].y) + ")\n";
                bounds_info += "Left bottom: (" + std::to_string(p_bounds[3].x) + ", " + std::to_string(p_bounds[3].y) + ")\n";

                frame->set_text(0, 1, bounds_info);
            }
            else if (game->get_current_scene() == Game::Scene::MENU && game->has_levels()) {
                unsigned int left_button_pos_x = 0;
                unsigned int right_button_pos_x = frame->get_width() - 2u;
                unsigned int buttons_y_axis = frame->get_height() / 2 - 2u;
                // Render left side scroll control button
                std::shared_ptr<Image> left_arrow = game->get_asset(
                    game->has_prev_level() ? ASSET_MENU_LEFT_ARROW : ASSET_MENU_LEFT_ARROW_TRANSPARENT);
                std::shared_ptr<Image> right_arrow = game->get_asset(
                    game->has_next_level() ? ASSET_MENU_RIGHT_ARROW : ASSET_MENU_RIGHT_ARROW_TRANSPARENT);

                // show the left button
                frame->draw_image(left_button_pos_x, buttons_y_axis, left_arrow);
                // show the right button
                frame->draw_image(right_button_pos_x, buttons_y_axis, right_arrow);

                // render level container
                auto c_level = game->get_level();
                std::string level_name = c_level->get_name();
                //Game::Level::Dificulty level_d = c_level->get_dificulty();
                //c_level->get_record();

                //unsigned int block_width = 10, block_height = 10;
                int text_pos_x = (frame->get_width() / 2) - ((unsigned int) level_name.size() / 2);
                frame->set_text(text_pos_x, frame->get_height() / 2, level_name);

            }
            else if (game->get_current_scene() == Game::Scene::MENU && !game->has_levels()) {
                frame->set_text(0, 0, "Levels not found");
            }

            game->render();

            // Wait for render signal
            std::unique_lock<std::mutex> l(mtx);
            cvar.wait(l);
        }
    });

    std::thread compute([&game, &cvar, &mtx]() {
        while (!game->check_signal(Game::Signal::EXIT)) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            // update camera movement
            // player movement
            // collisions
            if (game->get_current_scene() == Game::Scene::LEVEL) {
                std::lock_guard<std::mutex> l(mtx);
                auto level = game->get_level();
                auto player = game->get_player();

                // Move player
                player->move();

                // Check collisions
                auto env = level->get_environment();
                bool must_die = false;
                Vector2 intersection;

                for (auto& o : env) {
                    if (o.get_name() == "block:block") {
                        Block b(o);

                        intersection = physics::compute_collision(*player->get_collider(), *b.get_collider());

                        if (intersection != Vector2{ 0, 0 }) {
                            Vector2 p_vel = player->get_velocity();
                            Vector2 p_pos = player->get_position();
                            Vector2 normal = b.get_position() - p_pos;
                            normal.normalize();

                            if (intersection.y > 0) {
                                player->add_velocity({ 0.0, -p_vel.y });

                                if (normal.y < 0) {
                                    // move on top
                                    player->ground();
                                    player->set_position(p_pos + Vector2{ 0.0, intersection.y });
                                }
                                else if (normal.y > 0) {
                                    // move on bottom
                                    player->set_position(p_pos - Vector2{ 0.0, intersection.y });
                                }
                            }
                            else if (intersection.x > 0) {
                                must_die = true;
                                player->add_velocity({ -p_vel.x, 0.0 });

                                if (normal.x > 0) {
                                    // Move left
                                    player->set_position(p_pos - Vector2{ 0.0, intersection.x });
                                }
                                else if (normal.x < 0) {
                                    // Move right
                                    player->set_position(p_pos + Vector2{ 0.0, intersection.x });
                                }

                                break;
                            }
                        }
                    }
                }

                // Move
                level->get_camera()->move();
                

                if (must_die) {
                    level->next_attempt();
                }

                cvar.notify_all();
            }
        }
    });

    std::thread input([&game, &cvar, &mtx]() {
        while (!game->check_signal(Game::Signal::EXIT))
        {
            int ch = std::cin.get();
            if (game->get_current_scene() == Game::Scene::LEVEL) {
                std::lock_guard<std::mutex> l_guard(mtx);

                Vector2 p_vel = game->get_player()->get_velocity();

                if (ch == 'q') {
                    // Exit from level
                    auto l = game->get_level();
                    l->unload();
                    game->change_scene(Game::Scene::MENU);
                }
                else if (ch == 'r') {
                    // reload level
                    auto l = game->get_level();
                    l->next_attempt();
                }
                else if (ch == ' ') {
                    // Jump button
                    // Process player jump
                    auto l = game->get_level();
                    std::shared_ptr<Player> p = l->get_player();
                    if (p->grounded() /*|| p->in_orb()*/) {
                        p->add_velocity({ 0.0, 1.0 });
                    }
                }
                else if (ch == ',') {
                    p_vel.x = -1;
                    game->get_player()->set_velocity(p_vel);
                }
                else if (ch == '.') {
                    p_vel.x = 1;
                    game->get_player()->set_velocity(p_vel);
                }
                else if (ch == 'o') {
                    p_vel.y = 1;
                    game->get_player()->set_velocity(p_vel);
                }
                else if (ch == 'l') {
                    p_vel.y = -1;
                    game->get_player()->set_velocity(p_vel);
                }
                else if (ch == 's') {
                    // Stop the player
                    game->get_player()->set_velocity(Vector2{ 0, 0 });
                }
            }
            else if (game->get_current_scene() == Game::Scene::MENU) {
                if (ch == 'q') {
                    // Exit from game
                    game->make_signal(Game::Signal::EXIT);
                    // cvar.notify_all();
                }
                else if (ch == '>' || ch == '.') {
                    // scroll right level list
                    game->next_level();
                }
                else if (ch == '<' || ch == ',') {
                    // Scroll left level list
                    game->prev_level();
                }
                else if (ch == 'r') {
                    // Run map
                    auto l = game->get_level();
                    l->apply_camera(game->make_level_camera());
                    l->load();
                    l->setup();
                    game->change_scene(Game::Scene::LEVEL);
                }
            }
            cvar.notify_all();
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    });

    render.join();
    compute.join();
    input.join();

    terminal::raw(false);
    terminal::alternate_screen(false);
    terminal::display_cursor(true);

    // Print errors
    game->print_exceptions(std::cout);

    return 0;

}