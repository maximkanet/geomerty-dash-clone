/**
* Reference from ncurses library
* Author: Maksym Zavada
*/

#include <iostream>
#include <vector>
#include <string>

#ifdef _WIN32
	#include <windows.h>
#else
	#include <termios.h>
	#include <unistd.h>
	#include <sys/ioctl.h>
#endif

/**
 *  Main buffer 
 */
extern std::vector<std::string> BUFFER;

/**
* Virtual buffer
*/
extern std::vector<std::string> VIRTUAL_BUFFER;

/**
* Columns and lines number 
*/
extern int COLS, ROWS;

/**
* Initialize terminal
*/
void init();

/**
 * Return back to normal screen
 */
void endwin();

/**
* Get maximum width and height of terminal
*/
std::pair<size_t, size_t> get_max_xy();

/**
* Set raw mode for terminal
*/
void raw(bool enable);

/**
* Refresh terminal size
*/
void refresh_terminal_size();

// ! ===== INPUT =======

/**
* Get char from input
*/
char get_char();

// ! ===== CURSOR ======

/**
* Move cursor
*/
void move_cursor(int x, int y);

/**
* Display or hide cursor
*/
void display_cursor(bool display);

/**
* Refresh screen
*/
void refresh();

/**
* Clear terminal and virtual buffer
*/
void clear();

/**
* Set cursor color
*/
void color(int col);

/**
* Set background cursor color
*/
void background(int col);

/**
* Reset colors
*/
void reset();

//! ======== WORK WITH TEXT ========

/**
* Set text
*/
void set_text(std::string text, int x, int y);

//! ======= WORK WITH PIXELS =======

/**
* Set pixel in the specified point
*/
void set_pixel(char ch, int x, int y);

/**
* Get pixel from specified point
*/
char get_pixel(int x, int y);

/**
* Check if the pixel is available in the buffer
*/
bool pixel_exists(int x, int y);