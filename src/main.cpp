// Main header
#include "../include/main.hpp"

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

    Screen screen(121, 49);
    //std::string text = "Hello world";
 /*   screen.clear();
    screen.refresh();
    screen.color(235);
    screen.background(0);
    screen.print(text, 1, 3);
    screen.reset();
    screen.refresh();*/
    raw(true);
    int x = 4, y = 4;
    // Draw rectangle
    while (true) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        if (x == 10) x = 4;
        screen.clear();
        for (size_t j = 0; j < 10; ++j) {
            for (size_t i = 0; i < 10; ++i) {
                screen.set_pixel('#', x + i, y + j);
            }
        }
        screen.refresh();
        ++x;
    }
    raw(false);
    return 0;

    //window_config conf("window_config");
    //conf.save("window_config");
    //conf.save("Hello.txt");

    //! ========= TODO =========
    // - Make window
    // - Add loops (I/O, Compute, AI_Compute)

    raw(true); // Enable raw mode

    // Game initialization
    Game game;

    std::mutex mtx;

    auto input_handler = [&game, &mtx]() {
        std::unique_lock<std::mutex> l(mtx);
        l.unlock();
        while (1) {
            int status = game.input();
            if (status == STATE::EXIT) break;
        }
        l.lock();
        std::cout << "Input (" << std::this_thread::get_id() << ") thread: completed" << std::endl;
        l.unlock();
        };
    auto output_handler = [&game, &mtx]() {
        std::unique_lock<std::mutex> l(mtx);
        l.unlock();
        while (1) {
            int status = game.draw();
            if (status == STATE::EXIT) break;
        }
        l.lock();
        std::cout << "Output (" << std::this_thread::get_id() << ") thread: completed" << std::endl;
        l.unlock();
        };

    auto compute_handler = [&game, &mtx]() {
        std::unique_lock<std::mutex> l(mtx);
        l.unlock();
        while (1) {
            int status = game.update();
            if (status == STATE::EXIT) break;
        }
        l.lock();
        std::cout << "Compute (" << std::this_thread::get_id() << ") thread: completed" << std::endl;
        l.unlock();
        };

    std::thread input(input_handler);
    std::thread output(output_handler);
    std::thread compute(compute_handler);
    //std::thread ai_compute([&game]() {
    //    while (true) {
    //        int status = game.update_ai();
    //        if (status == Game::STATE::EXIT) break;
    //    }
    //    std::cout << "AI compute (" << std::this_thread::get_id() << ") thread: completed" << std::endl;
    //});

    input.join();
    output.join();
    compute.join();
    //ai_compute.join();

    raw(false); // Disable raw mode

    return 0;
}