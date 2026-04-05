#include "../include/terminal.hpp"

std::vector<std::string> BUFFER;
std::vector<std::string> VIRTUAL_BUFFER;

int COLS = 0, ROWS = 0;

void init() {
	std::cout << "\033[?1049h" << std::flush; // Switch to alternate screen buffer
	refresh_terminal_size();
}

void endwin() {
	std::cout << "\033[?1049l" << std::flush; // Switch back to normal screen buffer
}

void raw(bool enable) {
	#ifdef _WIN32
	HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE);
	DWORD mode;
	GetConsoleMode(hStdin, &mode);

	if (enable) {
		mode &= ~(ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT | ENABLE_PROCESSED_INPUT);
	}
	else {
		mode |= (ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT | ENABLE_PROCESSED_INPUT);
	}

	SetConsoleMode(hStdin, mode);
	#else
	static struct termios orig_term;
	if(enable) {
		tcgetattr(STDIN_FILENO, &orig_term);
		// atexit(disableRawMode);
		
		struct termios raw = orig_term;
		raw.c_lflag &= ~(ECHO | ICANON | ISIG | IEXTEN);
		raw.c_iflag &= ~(BRKINT | INPCK | ISTRIP | IXON | ICRNL);
		raw.c_oflag &= ~(OPOST);
		raw.c_cflag |= (CS8);
		
		tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
	} else {
		tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_term);
	}
	// enable ? system("stty raw") : system("stty cooked");
	#endif
}

std::pair<size_t, size_t> get_max_xy() {
	size_t cols, rows;
	
	#ifdef _WIN32
	CONSOLE_SCREEN_BUFFER_INFO csbi;
  
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
	#else
	winsize w;
	if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == -1) {
		// Error getting terminal size ...
        // std::cerr << "Error getting terminal size" << std::endl;
        w.ws_col = 0;
		w.ws_row = 0;
    }
	cols = w.ws_col;
	rows = w.ws_row;
	#endif
	return std::make_pair(cols, rows);
}

void refresh_terminal_size() {
	auto xy = get_max_xy();
	COLS = xy.first;
	ROWS = xy.second;
	// Resize screen
	BUFFER.resize(ROWS, std::string(COLS, '\0'));
	VIRTUAL_BUFFER.resize(ROWS, std::string(COLS, '\0'));
}

char get_char() {
	#ifdef _WIN32
		return _getch();
	#else
	char c;
	if (read(STDIN_FILENO, &c, 1) == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }
    return c;
	#endif
}

void move_cursor(int x, int y) {
    std::cout << "\033[" << y << ";" << x << "H" << std::flush;
}

void display_cursor(bool display = true) {
	std::cout << (display ? "\033[?25h" : "\033[?25l") << std::flush;
}

void refresh() {
	char* out_buf = new char[ROWS * COLS]{};
    for(size_t r = 0; r < ROWS; ++r) {
        for(size_t c = 0; c < COLS; ++c) {
			char virtual_char = VIRTUAL_BUFFER[r][c];
			char real_char = BUFFER[r][c];
			// Compare two buffers
			if(real_char != virtual_char) {
				BUFFER[r][c] = virtual_char;
				std::cout << "\033[" << r + 1 << ";" << c + 1 << "H";
				std::cout << virtual_char;
			}
        }
    }

	std::cout.flush();
}

void clear() {
    std::cout << "\033[2J" << std::flush;
    move_cursor(1, 1);
    for(size_t row = 0; row < ROWS; ++row) {
		for(size_t col = 0; col < COLS; ++col) {
			VIRTUAL_BUFFER[row][col] = '\0';
			BUFFER[row][col] = '\0';
		}
	}
}

void color(int col) {
	auto s_col = std::to_string(col);
	std::cout << "\x1B[38;5;" + s_col + "m" << std::flush;
}

void background(int col) {
	auto s_col = std::to_string(col);
	std::cout << "\x1B[48;5;" + s_col + "m" << std::flush;
}

void reset() {
	// ANSI color reset
	std::cout << "\x1B[m" << std::flush;
}

void set_text(std::string text, int x, int y) {
    size_t i = 0;
	size_t c_col = x;
	while(i < text.size()) {
		char chr = text[i];
		if(chr == '\n') {
			// Go to next line
			++y; c_col = x;
			// If line not on the screen then break the loop
			if(y >= COLS) break;
			++i; // skip `\n`
			continue;
		}
		// If the char on the screen write it to virtual buffer	
		if(c_col < COLS) VIRTUAL_BUFFER[y][c_col] = chr;
		++i;
		++c_col;
	}
}

void set_pixel(char ch, int x, int y) {
	if (x < 0 || x >= COLS || y < 0 || y >= ROWS) 
		throw std::invalid_argument("Invalid point coordinates.");

    VIRTUAL_BUFFER[y][x] = ch;
}

char get_pixel(int x, int y) {
	if (x < 0 || x >= COLS || y < 0 || y >= ROWS) 
		throw std::invalid_argument("Invalid point coordinates.");

	return BUFFER[y][x];
}

bool pixel_exists(int x, int y) {
	bool on_the_visible_line = x >= 0 && x < COLS;
	bool line_is_visible = y >= 0 && y < ROWS;
	return on_the_visible_line && line_is_visible;
}