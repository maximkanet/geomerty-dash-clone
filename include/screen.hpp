#include <iostream>
#include <vector>
#include <string>

#ifdef _WIN32
	#include <conio.h>
	#include <windows.h>
#else
	#include <termios.h>
	#include <unistd.h>
	#include <sys/ioctl.h>
#endif //  _WIN32

/*
* Singletone Terminal class
*
* Reference from ncurses lib
*/
class Terminal {
	std::vector<std::string> buffer;
	std::vector<std::string> virtual_buffer;

	int screen_cols;
	int screen_rows;

	Terminal();
	Terminal(Terminal& other) = delete;
	void operator=(const Terminal& o) = delete;
public:
	static Terminal* getInstance();

	/*
	* Get terminal columns number
	*/
	int get_cols() {
		return screen_cols;
	}

	/*
	* Get terminal lines number
	*/
	int get_rows() {
		return screen_rows;
	}

	/*
	* Check terminal size
	*/
	void refresh_terminal_size();

	/*
	* Enable or disable raw mode on the terminal/console
	*/
	void raw(bool enable);

	// ! ===== INPUT =======

	/*
	* Get char from input
	*/
	int get_char();

	// ! ===== CURSOR ======

	/*
	* Move cursor to specific position
	*/
	void move_cursor(int x, int y);

	/*
	* Display or hide cursor
	*/
	void display_cursor(bool display = true);

	/*
	* Refresh screen
	*/
	void refresh();

	/*
	* Clear color
	*/
	void clear();

	/*
	* Set cursor color
	*/
	void color(int col);

	/*
	* Set background cursor color
	*/
	void background(int col);

	/*
	* Reset colors
	*/
	void reset();

	//! ======== WORK WITH TEXT ========

	/*
	* Print text
	*/
	void set_text(const std::string& text, int x, int y);

	//! ======= WORK WITH PIXELS =======

	/*
	* Set the pixel in the specified point
	*/
	void set_pixel(char ch, int x, int y);

	/*
	* Get the pixel from specified point
	*/
	char get_pixel(int x, int y);

	/*
	* Check if the pixel is available in the buffer
	*/
	bool pixel_exists(int x, int y);
};