#include "../include/game.hpp"
#include <iostream>
#include <string>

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

    Game* game = new Game();
    game->init(); // create threads and run it
    game->run(); // run handling
    game->clean(); // deinitialize game
    delete game;

    return 0;
}