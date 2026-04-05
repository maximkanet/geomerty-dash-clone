#include <iostream>
#include <vector>
#include <string>

#ifdef  _WIN32
#include <conio.h>
#include <windows.h>
#endif //  _WIN32


/*
* Enable or disable raw mode on the terminal/console
*/
void raw(bool);

/*
* The screen
*/
class Screen {
	int width, height;
	std::vector<std::string> buffer;
	std::vector<std::string> virtual_buffer;
public:
	/*
	* Screen constructor where the first argument is columns, the second is rows
	*/
	explicit Screen(int, int);

	/*
	* Screen destructor
	*/
	~Screen();

	/*
	* Refresh screen
	*/
	void refresh();
	
	// ! ===== CURSOR ======
	
	/*
	* Move the cursor to the specified point
	*/
	void move_to(int, int);

	/*
	* Set cursor color
	*/
	void color(int);

	/*
	* Set background cursor color
	*/
	void background(int);

	/*
	* Reset colors
	*/
	void reset();

	/*
	* Clear color
	*/
	void clear();
	

	//! ======== WORK WITH TEXT ========

	/*
	* Print text
	*/
	void print(std::string&, int, int);

	//! ======= WORK WITH PIXELS =======

	/*
	* Set the pixel in the specified point
	*/
	void set_pixel(char, int, int);

	/*
	* Get the pixel from specified point
	*/
	char get_pixel(int, int);
};