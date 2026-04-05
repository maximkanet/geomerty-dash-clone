/**
 * Main file
 */
#include "../include/game.hpp"
#include "../include/terminal.hpp"
#include "../include/renderer.hpp"
#include <iostream>
#include <unordered_map>
#include <mutex>
#include <string>
#include <chrono>
#include <thread>
#ifdef _WIN32
    #include <conio.h>
#endif

// std::mutex mtx;

void read_input_buffer() {
    // raw(true);
    static char raw_input_buffer[16];
    char ch;
    std::cout << "\033[2J";
    if(read(STDERR_FILENO, raw_input_buffer, 15) > 0) std::cerr << "Error!" << std::endl;
    tcflush(STDIN_FILENO, TCIFLUSH);
    std::cout << "\033[2J";
    std::cout << "\033[1;1H";
    std::cout << "Input: " << raw_input_buffer << std::endl;
    // raw(false);
}

#include "../include/models.hpp"
#include <atomic>
#include <condition_variable>

// long now() {
//     auto now = std::chrono::high_resolution_clock::now();
//     long long now_in_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(now.time_since_epoch()).count();
//     return now_in_ns;
// }

// Projectile bullet("bullet", 10.0f);
// std::atomic<long> prev_frame_time;
// std::atomic<long> delta_time;
// std::condition_variable cv;
// std::atomic<int> max_iter(10);

// void handle_trajectory() {
//     bullet.accelerate(50.0f, 0);
//     int i = 0;
//     while(i < max_iter) {
//         std::unique_lock<std::mutex> l(mtx);
//         cv.wait(l);
//         bullet.move(delta_time);
//         // bullet.move(delta_time);
//         i++;
//     }
// }

// void draw_traectory() {
//     int current_frame = 0;

//     // init();
//     // raw(true);
//     // display_cursor(false);
//     prev_frame_time = now();
//     while (current_frame < max_iter)
//     {
//         std::this_thread::sleep_for(std::chrono::milliseconds(500));
//         std::lock_guard<std::mutex> l(mtx);
//         float x = bullet.get_world_pos().x;
//         float y = -bullet.get_world_pos().y;
//         y += 1;
//         std::string text = "Current pos: ";
//         text += "{";
//         text += std::to_string(x);
//         text += ", ";
//         text += std::to_string(-y);
//         text += "}";
//         // set_text(text, 0, 0);
//         // if(pixel_exists((int) x, (int) y)) set_pixel('*', (int) x, (int) y);
//         // refresh();
//         long rendered_at = now();
//         delta_time = rendered_at - prev_frame_time;
//         prev_frame_time = rendered_at;
//         current_frame++;
//         cv.notify_all();
//     }

//     std::cin.get();

//     // display_cursor(true);
//     // raw(false);
//     // endwin();
// }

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
        auto screen_size = terminal::get_win_size();
        LinuxInputManager im;
        Screen screen(screen_size.first, screen_size.second);

        terminal::alternate_screen(true);
        terminal::display_cursor(false);
        terminal::raw(true);
        
        std::condition_variable cv;
        std::mutex mtx;
        std::atomic<bool> exit(false);
        std::atomic<int> x(0);
        std::atomic<int> y(0);

        std::thread in([&mtx, &cv, &im, &exit, &x, &y](){
            while (!exit)
            {
                im.handle();
                if(im.get(IM_Q)) {exit = true; cv.notify_all(); break; }
                if(im.get(IM_W)) {
                    y -= 1;
                }
                if(im.get(IM_S)) {
                    y += 1;
                }
                if(im.get(IM_D)) {
                    x += 1;
                }
                if(im.get(IM_A)) {
                    x -= 1;
                }
                if(im.get(IM_Q) || im.get(IM_W) || im.get(IM_A) || im.get(IM_S) || im.get(IM_D)) {
                    cv.notify_all();
                }
                
            }
        });

        std::thread out([&mtx, &cv, &screen, &exit, &x, &y](){
            color rect_col = {0xe6, 0x39, 0x46};
            int w = 30, h = 10;
            while(!exit) {
                std::unique_lock<std::mutex> l(mtx);
                cv.wait(l);
                screen.clear();
                // Draw rectangle
                for(int j = 0; j < h; j++) {
                    for(int i = 0; i < w; i++) {
                        screen.merge_unit(FrameUnit(' ', &rect_col), x + i, y + j);
                    }
                }
                std::cout << screen.render() << std::flush;
            }
        });

        in.join();
        out.join();
        
        // std::cin.get();
        terminal::raw(false);
        terminal::display_cursor(true);
        terminal::alternate_screen(false);
        
    } catch (InputManagerException e) {
        std::cerr << e.what() << std::endl;
    }

    return 0;
}