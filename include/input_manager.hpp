/**
 * Reference from doom-ascii reposipory
 * https://github.com/wojciech-graj/doom-ascii/blob/master/src/d_event.c
 */

#include <vector>
#include <algorithm>
#include <queue>
#include <functional>
#include <unordered_map>
#include <thread>
#include <mutex>
#ifndef _WIN32
    #include <linux/input.h>
    #include <unistd.h>
    #include <stdio.h>
    #include <fcntl.h>
    #include <stdlib.h>
#endif

/* Input manager keys */

#define IM_ESCAPE 0x01
// Top numbers
#define IM_1 0x02
#define IM_2 0x03
#define IM_3 0x04
#define IM_4 0x05
#define IM_5 0x06
#define IM_6 0x07
#define IM_7 0x08
#define IM_8 0x09
#define IM_9 0x0a
#define IM_0 0x0b
#define IM_MINUS 0x0c
#define IM_EQUAL 0x0d
#define IM_BACKSPACE 0x0e
#define IM_TAB 0x0f

#define IM_Q 0x10
#define IM_W 0x11
#define IM_E 0x12
#define IM_A 0x1e
#define IM_S 0x1f
#define IM_D 0x20
#define IM_ENTER 0x1c
// Modificators
#define IM_SHIFT 0x2a
#define IM_CTRL 0x37
#define IM_ALT 0x38
#define IM_SPACE 0x39
// Arrows
#define IM_UP_ARROW 0x67
#define IM_LEFT_ARROW 0x69
#define IM_RIGHT_ARROW 0x6a
#define IM_DOWN_ARROW 0x6c


// template<typename _DATA_TYPE>
class KeyEvent {
    int type;
    int key_code;
    bool shift_state = 0;
    bool alt_state = 0;
    bool control_state = 0;
    // _DATA_TYPE data;
public:
    KeyEvent(int type, int key_code);

    int get_key_code() const;

    enum EventType {
        SUBMIT = 0, // for example: press Enter
        KEY_PRESSED = 1,
        KEY_RELEASED = 2
    };

    // _DATA_TYPE get_data();
};

// class Callback {
//     void operator() (KeyEvent ev);
//     bool operator==(const Callback& rhs);
// };

using Callback = std::function<void(KeyEvent)>;

class InputManager {
    std::vector<int> pressed_keys;
    // std::unordered_map<int, std::vector<Callback*>> event_handlers;
    std::queue<KeyEvent> events;
protected:
    /**
     * Convert key to input manager key
     */
    virtual int convert_key(int key) = 0;
public:
    /**
     * Set key as down 
     */
    void press_key(int key_code);

    /**
     * Set key as released
     */
    void release_key(int key_code);

    /**
     * The function that controls the work of the input manager
     * @throws InputManagerException
     */
    virtual void handle() = 0;

    /**
     * Returns true while the use holds down the key identified by key code
     */
    bool get(int key_code);
    
    /**
     * Add event handler
     */
    // void add_event_handler(int event_type, Callback callback);

    /**
     * Remove event handler
     */
    // void remove_event_handler(int event_type, Callback callback);
};

class InputManagerException : std::exception {
    const char* msg;
public:
    InputManagerException(const char* message);
    const char* what();
};

class LinuxInputManager : public InputManager {
    int fd; // file descriptor
    ssize_t n; // read bytes
    struct input_event ev; // input event
protected:
    /**
     * Convert key from linux event key code
     * to input manager key code
     */
    int convert_key(int key);
public:
    LinuxInputManager();
    ~LinuxInputManager();

    /**
     * Handle linux raw input
     */
    void handle();
};

class WindowsInputManager: public InputManager {};