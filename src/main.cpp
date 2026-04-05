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

    Game game(win_size.first, win_size.second);

    // Assets and levels folders can give from program arguments
    game.load_assets("assets");
    game.load_levels("data", "data/levels.meta");

    game.init();
    game.run();

    terminal::raw(false);
    terminal::alternate_screen(false);
    terminal::display_cursor(true);

    return 0;

}