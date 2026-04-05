// Main header
#include "../include/main.hpp"
#include "../include/terminal.hpp"
// #include "args_helper.cpp"
#include <unordered_map>
#include <mutex>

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

bool kbhit() {
    struct timeval tv = { 0L, 0L };
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    return select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv) > 0;
}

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

/**
 * Recognized options:
 * - `--help` - show information about this program
 * - `--window-size=[SIZEXY]` - set window size. For example `--window-size=1920x1080` 
 */
int main(int argc, char* argv[]) {
    // Get arguments from terminal
    // _ARGS_H init(argc, argv);
    // if(_ARGS_H has_args()) {
    //     auto it = _ARGS_H begin();
    //     while(it != _ARGS_H end()) {
    //         if(it->eq("--help") || it->eq("-h")) {
    //             // Out the help information
    //             std::cout << "The help information:" << std::endl;
    //             std::cout << " empty ..." << std::endl;
    //         } else if(it->eq("--window-size=x")) {
    //             // some logic ...
    //         } else {
    //             std::cout << "Game: unrecognized option --some-option" << std::endl;
    //             std::cout << "Try '--help' option for more information" << std::endl;
    //             return -1;
    //             // throw std::invalid_argument("unrecognized option --some-option");
    //         }
    //         it++;
    //     }        
    // }
    if(argc > 1 && std::string(argv[1]) == "--help") {
        std::cout << "About this application:" << std::endl;
        std::cout << "The tanks implementation in console" << std::endl;
        std::cout.flush();
        return 0;
    } else if(argc > 1 && std::string(argv[1]) == "--window-size") {
        std::cout << "Configure window size ..." << std::endl;
        return 0;
    }

    //window_config conf("window_config");
    //conf.save("window_config");
    //conf.save("Hello.txt");

    //! ========= TODO =========
    //// - Make window
    //// - Add loops (I/O, Compute, AI_Compute)

    // An idea that needs to be realized:
    /*  
        We have 3 modules of the program, these are: InputManager, 
        ScreenManager and Game (game implementation). These modules 
        are not very interconnected, so they will be easy to edit or 
        move to another project. It may be appropriate to make a kind 
        of Renderer that will prepare the game for rendering, that is, 
        if the game is rendered in the console, then there will be one 
        implementation of this system, if in a window on a specific 
        platform (Windows, Unix/Linux), then another.
    */

    return 0;
}