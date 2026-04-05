// Main header
#include "../include/main.hpp"
#include "../include/terminal.hpp"

window_config::window_config(const std::string path) {
    this->load(path);
}

void window_config::load(const std::string path) {
    std::ifstream file(path.c_str());
    if (!file.is_open()) {
        // Create config file and set default values ...
        std::cout << "Not opened\n";
        return;
    }
    std::string in;
    while (!file.eof()) {
        file >> in;
        std::cout << in << std::endl;
    }
}

void window_config::save(const std::string path) {
    std::ofstream file(path.c_str());
    if (!file.is_open()) {
        std::cout << "Not opened\n";
        return;
    }
    file << "width=" << width << std::endl;
    file << "height=" << height;
}

int main(int argc, char* argv[]) {

    int x = 0;
    init(); // Init terminal
    std::cout << COLS << std::endl;
    std::cout << ROWS << std::endl;
    raw(true);
    display_cursor(false);
    // Fill screen
    for(size_t j = 0; j < ROWS; ++j) {
        for(size_t i = 0; i < COLS; ++i) {
            if(pixel_exists(i, j)) set_pixel('@', i, j);
        }
    }
    refresh();
    int _x = 0;
    bool reverse = false;
    int max = 20;
    while(true) {
        // std::this_thread::sleep_for(std::chrono::seconds(1));
        char input = get_char();
        if(input == 'q') break;
        // Fill screen
        for(size_t j = 0; j < ROWS; ++j) {
            for(size_t i = 0; i < COLS; ++i) {
                if(pixel_exists(i, j)) set_pixel('@', i, j);
            }
        }
        set_text("Input: " + input, 0, 0);
        set_pixel('H', 0 + _x, 1);
        set_pixel('e', 1 + _x, 1);
        set_pixel('l', 2 + _x, 1);
        set_pixel('l', 3 + _x, 1);
        set_pixel('o', 4 + _x, 1);
        refresh();
        // reverse ? --_x : ++_x;
        // if(_x < 0) {
        //     reverse = false;
        //     _x = 0;
        // } else if (_x > max) {
        //     reverse = true;
        //     _x = max;
        // }
    }
    
    refresh();
    refresh();
    refresh();
    // while(1) {
    //     std::this_thread::sleep_for(std::chrono::milliseconds(50));
    //     clear();
    //     // Fill screen
    //     for(size_t j = 0; j < ROWS; ++j) {
    //         for(size_t i = 0; i < COLS; ++i) {
    //             if(pixel_exists(i, j)) set_pixel('@', i, j);
    //         }
    //     }
    //     set_text("Hello world", x + 1, 1);
    //     // Draw rectangle
    //     for(size_t j = 0; j < 4; ++j){
    //         for(size_t i = 0; i < 4; ++i) {
    //             int _x = x+i+1, _y = 2+j;
    //             if(pixel_exists(_x, _y)) set_pixel('*', _x, _y);
    //         }
    //     }

    //     refresh();
    //     ++x;
    //     if(x == 150) break;
    // }
    raw(false);
    clear();
    display_cursor(true);
    return 0;

    // Get arguments from terminal
    Args args(argc, argv);

    if (args.has("--help") || args.has("-h")) {
        // Show help info ...
        std::cout << "This is help info" << std::endl;
        return 0;
    }

    if (args.has("--window") || args.has("-w")) {
        auto a = args.has("-w") ? args.get("-w") : args.get("--window");
        for (const auto& arg : a) {
            std::cout << arg << " ";
        }
    }

    //window_config conf("window_config");
    //conf.save("window_config");
    //conf.save("Hello.txt");

    //! ========= TODO =========
    // - Make window
    // - Add loops (I/O, Compute, AI_Compute)

    // raw(true); // Enable raw mode

    // // Game initialization
    // Game game;

    // std::mutex mtx;

    // auto input_handler = [&game, &mtx]() {
    //     std::unique_lock<std::mutex> l(mtx);
    //     l.unlock();
    //     while (1) {
    //         int status = game.input();
    //         if (status == STATE::EXIT) break;
    //     }
    //     l.lock();
    //     std::cout << "Input (" << std::this_thread::get_id() << ") thread: completed" << std::endl;
    //     l.unlock();
    //     };
    // auto output_handler = [&game, &mtx]() {
    //     std::unique_lock<std::mutex> l(mtx);
    //     l.unlock();
    //     while (1) {
    //         int status = game.draw();
    //         if (status == STATE::EXIT) break;
    //     }
    //     l.lock();
    //     std::cout << "Output (" << std::this_thread::get_id() << ") thread: completed" << std::endl;
    //     l.unlock();
    //     };

    // auto compute_handler = [&game, &mtx]() {
    //     std::unique_lock<std::mutex> l(mtx);
    //     l.unlock();
    //     while (1) {
    //         int status = game.update();
    //         if (status == STATE::EXIT) break;
    //     }
    //     l.lock();
    //     std::cout << "Compute (" << std::this_thread::get_id() << ") thread: completed" << std::endl;
    //     l.unlock();
    //     };

    // std::thread input(input_handler);
    // std::thread output(output_handler);
    // std::thread compute(compute_handler);
    // //std::thread ai_compute([&game]() {
    // //    while (true) {
    // //        int status = game.update_ai();
    // //        if (status == Game::STATE::EXIT) break;
    // //    }
    // //    std::cout << "AI compute (" << std::this_thread::get_id() << ") thread: completed" << std::endl;
    // //});

    // input.join();
    // output.join();
    // compute.join();
    // //ai_compute.join();

    // raw(false); // Disable raw mode

    return 0;
}