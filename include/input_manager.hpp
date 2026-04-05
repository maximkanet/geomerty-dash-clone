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

#define W 0x57
#define A 0x41
#define S 0x53
#define D 0x44
#define KEY_ENTER 13
#define KEY_ESCAPE 27
#define KEY_UP_ARROW 0xAD
#define KEY_DOWN_ARROW 0xAF
#define KEY_RIGHT_ARROW 0xAE
#define KEY_LEFT_ARROW 0xAC
#define KEY_FIRE 0xA3
#define KEY_RSHIFT (0x80+0x36)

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

using Callback = std::function<void(KeyEvent)>;

class InputManager {
    std::vector<int> pressed_keys;
    std::unordered_map<int, std::vector<Callback>> event_handlers;
    std::queue<KeyEvent> events;

    /**
     * Set key as down 
     */
    void press_key(int key_code);

    /**
     * Set key as released
     */
    void release_key(int key_code);

    KeyEvent* pop_event();
public:

    /**
     * The function that controls the work of the input manager
     */
    void handle();

    /**
     * Returns true while the use holds down the key identified by key code
     */
    bool get(int key_code);
    
    /**
     * Add event handler
     */
    void add_event_handler(int event_type, Callback callback);

    /**
     * Remove event handler
     */
    void remove_event_handler(int event_type, Callback callback);
};