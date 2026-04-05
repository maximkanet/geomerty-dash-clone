#include "../include/screen.hpp"

Terminal::Terminal() {}

Terminal* Terminal::getInstance() {
	/*
	* Terminal instance
	*/
	static Terminal* instance = nullptr;

	if(!instance) {
		instance = new Terminal();
	}
	return instance;
}

void Terminal::refresh_terminal_size() {
	struct winsize w;

    // Get the window size
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == -1) {
		// Error getting terminal size ...
        // std::cerr << "Error getting terminal size" << std::endl;
        w.ws_col = 100;
		w.ws_row = 100;
    }
	this->screen_cols = w.ws_col;
	this->screen_rows = w.ws_row;
	// Resize screen
	buffer = std::vector<std::string>(screen_rows, std::string(screen_cols, ' '));
	virtual_buffer = std::vector<std::string>(screen_rows, std::string(screen_cols, ' '));
}

void Terminal::raw(bool set)
{
#ifdef _WIN32
	HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE);
	DWORD mode;
	GetConsoleMode(hStdin, &mode);

	if (set) {
		mode &= ~(ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT | ENABLE_PROCESSED_INPUT);
	}
	else {
		mode |= (ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT | ENABLE_PROCESSED_INPUT);
	}

	SetConsoleMode(hStdin, mode);
#else
	// if(set) {
	// 	tcgetattr(STDIN_FILENO, &orig_termios);
	// 	// atexit();

	// 	termios raw = orig_termios;
	// 	raw.c_lflag &= ~(ECHO | ICANON | ISIG | IEXTEN);
	// 	raw.c_iflag &= ~(BRKINT | INPCK | ISTRIP | IXON | ICRNL);
	// 	raw.c_oflag &= ~(OPOST);
	// 	raw.c_cflag |= (CS8);

	// 	tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
	// } else {
	// 	tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios);
	// }
#endif
}

int Terminal::get_char() {
	#ifdef _WIN32
		return _getch();
	#else
		return std::cin.get();
	#endif
}

void Terminal::move_cursor(int x, int y) {
	std::cout << "\033[" << y << ";" << x << "H";
}

void Terminal::display_cursor(bool display) {
	if(display) {
		std::cout << "\033[?25h";
	} else {
		std::cout << "\033[?25l";
	}
}

void Terminal::refresh()
{
	for(size_t row = 0; row < screen_rows; ++row) {
		for(size_t col = 0; col < screen_cols; ++col) {
			if(buffer[row][col] != virtual_buffer[row][col]) {
				buffer[row][col] = virtual_buffer[row][col];
				move_cursor(row+1, col+1);
				std::cout << buffer[row][col];
			}
		}
	}
}

void Terminal::clear()
{
	std::cout << "\033[2J";

	move_cursor(1, 1);

	for(size_t row = 0; row < screen_rows; ++row) {
		for(size_t col = 0; col < screen_cols; ++col) {
			virtual_buffer[row][col] = ' ';
			// TODO: set main buffer 
		}
	}
}

void Terminal::color(int col)
{
	auto s_col = std::to_string(col);
	std::cout << "\x1B[38;5;" + s_col + "m";
}

void Terminal::background(int col)
{
	auto s_col = std::to_string(col);
	std::cout << "\x1B[48;5;" + s_col + "m";
}

void Terminal::reset()
{
	// ANSI color reset
	std::cout << "\x1B[m";
}

void Terminal::set_text(const std::string& text, int x, int y)
{
	// if (x < 0 || x >= screen_cols || y < 0 || y >= screen_rows) 
	// 	throw std::invalid_argument("Invalid point coordinates.");

	for (size_t i = 0; i < text.size(); ++i) {
		if (text[i] == '\n') ++y;
		if (x + i >= screen_cols || y >= screen_rows) break;
		virtual_buffer[y][x + i] = text[i];
	}
}

void Terminal::set_pixel(char ch, int x, int y)
{
	if (x < 0 || x >= screen_cols || y < 0 || y >= screen_rows) 
	// 	throw std::invalid_argument("Invalid point coordinates.");
		return;

	virtual_buffer[y][x] = ch;
}

char Terminal::get_pixel(int x, int y)
{
	if (x < 0 || x >= screen_cols || y < 0 || y >= screen_rows) 
		throw std::invalid_argument("Invalid point coordinates.");

	return buffer[y][x];
}

bool Terminal::pixel_exists(int x, int y) {
	return !(x < 0 || x >= screen_cols || y < 0 || y >= screen_rows);
}