/**
 * Main file
 */
#include "../include/game.hpp"
#include "../include/terminal.hpp"
#include <iostream>
#include <unordered_map>
#include <mutex>
#include <string>
#include <chrono>
#include <thread>
#ifdef _WIN32
    #include <conio.h>
#endif

std::mutex mtx;

void read_input_buffer() {
    raw(true);
    static char raw_input_buffer[16];
    char ch;
    std::cout << "\033[2J";
    if(read(STDERR_FILENO, raw_input_buffer, 15) > 0) std::cerr << "Error!" << std::endl;
    tcflush(STDIN_FILENO, TCIFLUSH);
    std::cout << "\033[2J";
    std::cout << "\033[1;1H";
    std::cout << "Input: " << raw_input_buffer << std::endl;
    raw(false);
}

#include "../include/models.hpp"
#include <atomic>
#include <condition_variable>

long now() {
    auto now = std::chrono::high_resolution_clock::now();
    long long now_in_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(now.time_since_epoch()).count();
    return now_in_ns;
}

Projectile bullet("bullet", 10.0f);
std::atomic<long> prev_frame_time;
std::atomic<long> delta_time;
std::condition_variable cv;
std::atomic<int> max_iter(10);

void handle_trajectory() {
    bullet.accelerate(50.0f, 0);
    int i = 0;
    while(i < max_iter) {
        std::unique_lock<std::mutex> l(mtx);
        cv.wait(l);
        bullet.move(delta_time);
        // bullet.move(delta_time);
        i++;
    }
}

void draw_traectory() {
    int current_frame = 0;

    init();
    raw(true);
    display_cursor(false);
    prev_frame_time = now();
    while (current_frame < max_iter)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        std::lock_guard<std::mutex> l(mtx);
        float x = bullet.get_world_pos().x;
        float y = -bullet.get_world_pos().y;
        y += 1;
        std::string text = "Current pos: ";
        text += "{";
        text += std::to_string(x);
        text += ", ";
        text += std::to_string(-y);
        text += "}";
        set_text(text, 0, 0);
        if(pixel_exists((int) x, (int) y)) set_pixel('*', (int) x, (int) y);
        refresh();
        long rendered_at = now();
        delta_time = rendered_at - prev_frame_time;
        prev_frame_time = rendered_at;
        current_frame++;
        cv.notify_all();
    }

    std::cin.get();

    display_cursor(true);
    raw(false);
    endwin();
}

/**
 * Recognized options:
 * - `--help` - show information about this program
 * - `--window-size=[SIZEXY]` - set window size. For example `--window-size=1920x1080` 
 */
int main(int argc, char* argv[]) {
    // std::string option(argv[1]);
    // // Get arguments from terminal
    // if(argc > 1 && option.find("--help") != std::string::npos) {
    //     std::cout << "About this application:" << std::endl;
    //     std::cout << "The tanks implementation in console" << std::endl;
    //     std::cout.flush();
    //     return 0;
    // } else if(argc > 1 && option.find("--window-size=") != std::string::npos) {
    //     std::cout << "Configure window size ..." << std::endl;
    //     return 0;
    // }
    try {
        LinuxInputManager im;
        std::vector<char> pressed_keys;
        // im.add_event_handler(KeyEvent::KEY_PRESSED, [](KeyEvent e){

        // });
        init();
        raw(true);
        display_cursor(false);
        while(true) {
            im.handle();
            if(im.get(IM_Q)) break;
            if(im.get(IM_W)) pressed_keys.push_back('W');
            if(im.get(IM_A)) pressed_keys.push_back('A');
            if(im.get(IM_S)) pressed_keys.push_back('S');
            if(im.get(IM_D)) pressed_keys.push_back('D');
            if(!pressed_keys.empty()) {
                std::stringstream ss;
                ss << "Pressed: ";
                for(char key: pressed_keys) {
                    ss << key << ", ";
                }
                ss << "\n";
                clear();
                set_text(ss.str(), 0, 0);
                refresh();
            } 
            pressed_keys.clear();
        }
        display_cursor(true);
        raw(false);
        endwin();
    } catch (InputManagerException e) {
        std::cerr << e.what() << std::endl;
    }

    return 0;
}