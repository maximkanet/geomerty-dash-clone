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

void control_rectangle() {
    init();
    raw(true);
    display_cursor(false);
    clear();
    set_text("Hello world!", 1, 2);
    set_text("Hello world 2!", 1, 3);
    set_text("Hello world 3!", 1, 4);
    refresh();
    clear();
    set_text("Hello world!", 2, 0);
    set_text("Hello world 2!", 2, 3);
    set_text("Hello world 3!", 2, 4);
    refresh();
    char ch = 0;
    int it = 0;
    int max = 10;
    int x = 0, y = 0, width = 1, height = 1;
    while(ch != 'q') {
        ch = get_char();
        clear();
        std::string text = "Input: ";
        // text += std::to_string((int) ch);
        text += ch;
        // set_text(text, 0, 0);
        if(ch == 'z') {
            width += 1; 
            height += 1;
        }
        if(ch == 'x') {
            if(width > 0)
                width -= 1;
            if(height > 0)
                height -= 1;
        }
        if(ch == 'd') x += 1;
        else if(ch == 'a') x -= 1;
        else if (ch == 'w') y -= 1;
        else if (ch == 's') y += 1;
        // draw rectangle
        for(size_t i = 0; i < height; ++i) {
            for(size_t j = 0; j < width; ++j) {
                if(pixel_exists(x + j, y + i)) 
                    set_pixel('*', x + j, y + i);
            }
        }
        set_text(text, 0, 0);
        refresh();
    }
    // get_char();
    display_cursor(true);
    raw(false);
    endwin();
}

void draw_animated_rectangle() {
    int width = 4, height = 4;
    int x = 0, y = 1;
    int count = 200;

    init();
    raw(true);
    display_cursor(false);

    while(x < count) {
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        std::lock_guard<std::mutex> l(mtx);
        clear();
        std::string curr_pos = "Current position: ";
        curr_pos += std::to_string(x);
        curr_pos += ", ";
        curr_pos += std::to_string(y);
        set_text(curr_pos, 0, 0);
        // Draw rectangle
        for(int j = 0; j < height; ++j) {
            for(int i = 0; i < width; ++i) {
                if(pixel_exists(i + x, y + y))
                    set_pixel('*', x + i, y + j);
            }
        }
        refresh();
        ++x;
    }

    display_cursor(true);
    raw(false);
    endwin();
}

#define INPUT_BUFFER_LEN 16u
#define EVENT_BUFFER_LEN (INPUT_BUFFER_LEN * 2u - 1u)

#define KEY_ENTER 13
#define KEY_ESCAPE 27
#define KEY_UP_ARROW 0xAD
#define KEY_DOWN_ARROW 0xAF
#define KEY_RIGHT_ARROW 0xAE
#define KEY_LEFT_ARROW 0xAC
#define KEY_FIRE 0xA3
#define KEY_RSHIFT (0x80+0x36)
#define KEY_Q 0x71
char input_buffer[INPUT_BUFFER_LEN]{};
uint16_t event_buffer[INPUT_BUFFER_LEN]{};
uint16_t *event_buf_loc;

char convert_key(char ** buf) {
    switch (**buf)
    {
    case '\012':
        (*buf)++;
        return KEY_ENTER;
    case '\033':
        (*buf)++;
        switch(**buf) {
            case '[':
            (*buf)++;
            switch(**buf) {
                case 'A':
                    (*buf)++;
                    return KEY_UP_ARROW;
                case 'B':
                    (*buf)++;
                    return KEY_DOWN_ARROW;
                case 'C':
                    (*buf)++;
                    return KEY_RIGHT_ARROW;
                case 'D':
                    (*buf)++;
                    return KEY_LEFT_ARROW;
            }
            default:
            return KEY_ESCAPE;
        }
    case ' ':
        (*buf)++;
        return KEY_FIRE;
    default:
        return std::tolower(*((*buf)++));
    }
}

/**
 * we cannot handle holding down multiple buttons at the same 
 * time, due to limitations in terminal input processing
 */

void read_raw_input() {
    static char prev_input_buffer[INPUT_BUFFER_LEN]{};
    static char raw_input_buffer[INPUT_BUFFER_LEN]{};

    // Copy current input buffer to prev input buffer
    for(size_t i = 0; i < INPUT_BUFFER_LEN; ++i) {
        prev_input_buffer[i] = input_buffer[i];
    }
    // Set '\0' for raw_input_buffer
    for(size_t i = 0; i < INPUT_BUFFER_LEN; ++i) {
        raw_input_buffer[i] = '\0';
    }
    // Reset input_buffer
    for(size_t i = 0; i < INPUT_BUFFER_LEN; ++i) {
        input_buffer[i] = '\0';
    }
    // Reset event_buffer
    for(size_t i = 0; i < EVENT_BUFFER_LEN; ++i) {
        event_buffer[i] = '\0';
    }
    event_buf_loc = event_buffer;
    #ifndef _WIN32
    read(2, raw_input_buffer, INPUT_BUFFER_LEN - 1u);
    #endif
    std::cout << "\033[0;0H" << "Input: ";
    for(u_char ch: raw_input_buffer) {
        std::cout << ch << " ,";
    }
    std::cout << std::endl << std::flush;
    // Convert keys
    char* raw_input_buffer_loc = raw_input_buffer;
    char* input_buffer_loc = input_buffer;
    while(*raw_input_buffer_loc)
        *input_buffer_loc++ = convert_key(&raw_input_buffer_loc);

    /* construct event array */
    int i,j;
    for (i = 0; input_buffer[i]; i++) {
		/* skip duplicates */
		for (j = i + 1; input_buffer[j]; j++) {
			if (input_buffer[i] == input_buffer[j])
				goto LBL_CONTINUE_1;
		}

		/* pressed events */
		for (j = 0; prev_input_buffer[j]; j++) {
			if (input_buffer[i] == prev_input_buffer[j])
				goto LBL_CONTINUE_1;
		}
		*event_buf_loc++ = 0x0100 | input_buffer[i];

	LBL_CONTINUE_1:;
	}

    // Depress events
    for(i = 0; prev_input_buffer[i]; ++i) {
        for(j = 0; input_buffer[j]; ++j) {
            if(prev_input_buffer[i] == input_buffer[j]) {
                goto LBL_CONTINUE;
            }
        }
        *event_buf_loc++ = 0xFF & prev_input_buffer[i];
        LBL_CONTINUE:;
    }

    event_buf_loc = event_buffer;
}

int get_key(int *pressed, unsigned char* key) {
    if(!*event_buf_loc) return 0;
    *pressed = *event_buf_loc >> 0;
    *key = *event_buf_loc & 0xFF;
    event_buf_loc++;
    return 1;
}

static int shift_down = 0;

static void update_shift_status(int pressed, u_char key) {
    int change;
    change = pressed ? 1 : -1;

    if(key == KEY_RSHIFT) {{
        shift_down += change;
    }} 
}

void handle_input() {
    init();
    raw(true);
    display_cursor(false);
    while(true) {
        int pressed;
        u_char key;

        read_raw_input();
        while(get_key(&pressed, &key)) {
            update_shift_status(pressed, key);

            if(pressed) {

            } else {
                
            }
        }
        // clear();
        // // Show input buffer
        // std::stringstream ss;
        // ss << "Input array: ";
        // for(char pressed_key: event_buffer) {
        //     ss << pressed_key << ", ";
        // }
        // ss << std::endl;
        // set_text(ss.str(), 0, 0);
        // refresh();
    }
    display_cursor(true);
    raw(false);
    endwin();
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

    std::thread traectory(draw_traectory);
    std::thread compute(handle_trajectory);

    traectory.join();
    compute.join();

    return 0;
}