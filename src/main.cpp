#include "../include/game.hpp"
#include "../include/renderer/renderer.hpp"
#include "../include/terminal.hpp"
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

    size_t f_width = 209, f_height = 51;

    std::shared_ptr<TerminalRenderer> r = std::make_shared<TerminalRenderer>(f_width, f_height);
    std::shared_ptr<Game> game = std::make_shared<Game>();

    game->apply_renderer(r);
    game->load_player_data("where?");
    game->load_assets("assets");
    game->load_levels("data/levels", "data/levels/levels.meta");

    game->change_scene(Game::Scene::MENU);

    std::mutex mtx;
    std::condition_variable cvar;

    // Render thread
    std::thread render([&mtx, &cvar, &game]() {
        while (!game->check_signal(Game::Signal::EXIT)) {
            std::unique_lock<std::mutex> l(mtx);
            cvar.wait(l);
            
            auto frame = game->get_renderer()->new_frame();

            if (game->get_current_scene() == Game::Scene::LEVEL) {
                std::shared_ptr<Game::Level> level_ptr = game->get_level();
                // Prepare objects for level
                std::shared_ptr<FollowCamera> camera_ptr = game->make_level_camera();
                std::shared_ptr<Player> p = game->get_player();

                level_ptr->apply_camera(camera_ptr);
                level_ptr->spawn_player({ 0, 0 }, p);

                std::vector<GameObjectType> env_ptr = level_ptr->get_environment();
                std::shared_ptr<Player> player = level_ptr->get_player();

                // The lambda function for drawing sprites if on screen
                auto draw_obj = [&game, &camera_ptr, &frame](GameObjectType& obj) -> void {
                    std::shared_ptr<Image> asset = game->get_asset(obj.get_name_only());
                    Vector2 proj = camera_ptr->projection(obj.get_position());

                    // Get left and rigth corner coordinates
                    int top_left_x = (int)proj.x - asset->get_width() / 2;
                    int top_left_y = (int)proj.y - asset->get_height() / 2;
                    int bottom_right_x = (int)proj.x + asset->get_width() / 2;
                    int bottom_right_y = (int)proj.y + asset->get_height() / 2;

                    // Check if both corner NOT on screen
                    if (!on_screen(top_left_x, top_left_y, 0, frame->get_width(), 0, frame->get_height()) &&
                        !on_screen(bottom_right_x, bottom_right_y, 0, frame->get_width(), 0, frame->get_height()))
                        return;

                    // Draw image
                    frame->draw_image((unsigned int)top_left_x, (unsigned int)top_left_y, asset.get());
                };

                // Draw environment
                for (auto& obj : env_ptr) {
                    draw_obj(obj);
                }

                // Draw player
                draw_obj(*player);
            }
            else if (game->get_current_scene() == Game::Scene::MENU && game->has_levels()) {
                unsigned int left_button_pos_x = 0;
                unsigned int left_button_pos_y = 0;
                // Render left side scroll control button
                std::shared_ptr<Image> left_arrow = game->get_asset(
                    game->has_prev_level() ? ASSET_MENU_LEFT_ARROW : ASSET_MENU_LEFT_ARROW_TRANSPARENT);
                std::shared_ptr<Image> right_arrow = game->get_asset(
                    game->has_next_level() ? ASSET_MENU_RIGHT_ARROW : ASSET_MENU_RIGHT_ARROW_TRANSPARENT);

                // show the left button
                frame->draw_image(left_button_pos_x, left_button_pos_y, left_arrow.get());
                // show the right button
                frame->draw_image(left_button_pos_x, left_button_pos_y, right_arrow.get());

                // render level container
                std::shared_ptr<Game::Level> c_level = game->get_level();
                std::string level_name = c_level->get_name();
                //Game::Level::Dificulty level_d = c_level->get_dificulty();
                //c_level->get_record();

                //unsigned int block_width = 10, block_height = 10;
                unsigned int text_pos = (frame->get_width() / 2) - (level_name.size() / 2);
                frame->set_text(text_pos, frame->get_height() / 2, level_name);
            }
            else if (game->get_current_scene() == Game::Scene::MENU && !game->has_levels()) {
                frame->set_text(0, 0, "Levels not found");
            }

            game->render();
        }
    });

    std::thread compute([&game]() {
        while (!game->check_signal(Game::Signal::EXIT)) {
            // update camera movement
            // player movement
            // collisions
        }
    });

    std::thread check_collisions([&game]() {
        while (!game->check_signal(Game::Signal::EXIT)) {
            // check collisions
            bool must_die = false;

            // for each game object calculate collison with player
            // if player collided with game object 
            // If a player encounters a situation where he or she can die, restart the level

            /* For each game object :
                Get collision info with player

                If gravity is positive
                    Check collisions on the bottom game object
                Else
                    Check collisions on the top game obejct

                If player has collision with game object on the left side
                    Send restart signal
                Else player has collision with game object
                    If game object is 'ground'
                        Player grounded set true
                        Normalize player position
                    Else if game object is 'emeny block'
                        Send restart signal
            */

            if (must_die) {
                game->get_level()->next_attempt();
            }
        }
    });

    std::thread input([&game, &cvar]() {
        while (!game->check_signal(Game::Signal::EXIT))
        {
            int ch = std::cin.get();
            if (game->get_current_scene() == Game::Scene::LEVEL) {
                if (ch == 'q') {
                    // Exit from level
                    std::shared_ptr<Game::Level> l = game->get_level();
                    l->save("where?");
                    l->unload();
                    game->change_scene(Game::Scene::MENU);
                }
                else if (ch == 'r') {
                    // reload level
                    std::shared_ptr<Game::Level> l = game->get_level();
                    l->save("where?");
                    l->next_attempt();
                }
                else if (ch == ' ') {
                    // Jump button
                    // Process player jump
                    std::shared_ptr<Game::Level> l = game->get_level();
                    std::shared_ptr<Player> p = l->get_player();
                    p->jump(0.1); // If player collides with orb he can jump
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
                    std::shared_ptr<Game::Level> l = game->get_level();
                    l->load();
                    l->apply_camera(game->make_level_camera());
                    game->change_scene(Game::Scene::LEVEL);
                    // cvar.notify_all();
                }
            }
            cvar.notify_all();
        }
    });

    render.join();
    compute.join();
    check_collisions.join();
    input.join();

    terminal::raw(false);
    terminal::alternate_screen(false);
    terminal::display_cursor(true);

    // Print errors
    game->print_exceptions(std::cout);

    return 0;
}