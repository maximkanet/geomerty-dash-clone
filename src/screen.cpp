#include "../include/screen.hpp"

void raw(bool set) {
#ifndef _WIN32:
	set ? system("stty raw") : system("stty cooked");
#else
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
#endif
}

Screen::Screen(int w, int h)
{
	// Initialize buffer
	for (size_t i = 0; i < h; ++i) {
		buffer.push_back(std::string(w, ' '));
	}

	// Initialize virtual buffer
	for (size_t i = 0; i < h; ++i) {
		virtual_buffer.push_back(std::string(w, ' '));
	}

	this->width = w;
	this->height = h;
}

Screen::~Screen()
{
	buffer.~vector();
	virtual_buffer.~vector();
}

void Screen::refresh()
{
	for (size_t j = 0; j < height; ++j) {
		for (size_t i = 0; i < width; ++i) {
			if (buffer[j][i] != virtual_buffer[j][i]) {
				buffer[j][i] = virtual_buffer[j][i];
				// Refresh on screen
				auto s_row = std::to_string(j);
				auto s_col = std::to_string(i);
				// Set pixel on the terminal screen
				std::cout << "\033[" + s_row + ";" + s_col + "H" << buffer[j][i];
			}
		}
	}
}

void Screen::move_to(int x, int y)
{
	if (x < 0) x = 0;
	else if (x >= width) x = width - 1;

	if (y < 0) y = 0;
	else if (y >= height) y = height - 1;

	auto s_col = std::to_string(x);
	auto s_row = std::to_string(y);
	std::cout << "\033[" + s_row + ";" + s_col + "H";
}

void Screen::color(int col)
{
	auto s_col = std::to_string(col);
	std::cout << "\x1B[38;5;" + s_col + "m";
}

void Screen::background(int col)
{
	auto s_col = std::to_string(col);
	std::cout << "\x1B[48;5;" + s_col + "m";
}

void Screen::reset()
{
	// ANSI color reset
	std::cout << "\x1B[m";
}

void Screen::clear()
{
	// ANSI clear
	std::cout << "\x1B[2J\x1B[H";

	for (size_t j = 0; j < height; ++j) {
		for (size_t i = 0; i < width; ++i) {
			virtual_buffer[j][i] = ' ';
		}
	}
}

void Screen::print(std::string& text, int x, int y)
{
	if (x < 0 || x >= width || y < 0 || y >= height) 
		throw std::invalid_argument("Invalid point");

	for (size_t i = 0; i < text.size(); ++i) {
		if (text[i] == '\n') ++y;
		if (x + i >= width || y >= height) break;
		virtual_buffer[y][x + i] = text[i];
	}
}

void Screen::set_pixel(char ch, int x, int y)
{
	if (x < 0 || x >= width || y < 0 || y >= height) 
		throw std::invalid_argument("Invalid point");

	virtual_buffer[y][x] = ch;
}

char Screen::get_pixel(int x, int y)
{
	if (x < 0 || x >= width || y < 0 || y >= height) 
		throw std::invalid_argument("Invalid point");
	return buffer[y][x];
}
