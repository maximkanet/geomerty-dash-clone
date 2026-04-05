#include "../include/input_manager.hpp"

KeyEvent::KeyEvent(int type, int key_code)
    : type(type), key_code(key_code)
{}

int KeyEvent::get_key_code() const {
    return key_code;
}

void InputManager::press_key(int key_code) {
    auto key_already_pressed = std::find(pressed_keys.begin(), pressed_keys.end(), key_code);
    if(key_already_pressed != pressed_keys.end()) 
        /**
         * If the key is already pressed, we do not need to process it
         */
        return;

    pressed_keys.push_back(key_code);

    // Add event to queue
    KeyEvent event(KeyEvent::KEY_PRESSED, (char) key_code);
    events.push(event);
}

void InputManager::release_key(int key_code) {
    auto key_already_pressed = std::find(pressed_keys.begin(), pressed_keys.end(), key_code);
    if(key_already_pressed == pressed_keys.end())
        /**
         * If the key is already released, we don't need to process it
         */
        return;
    
    pressed_keys.erase(key_already_pressed);

    // Add event to queue
    KeyEvent event(KeyEvent::KEY_RELEASED, (char) key_code);
    events.push(event);
}

bool InputManager::get(int key_code) {
    auto key_it = std::find(pressed_keys.begin(), pressed_keys.end(), key_code);
    return key_it != pressed_keys.end();
}

// void InputManager::add_event_handler(int event_type, Callback callback) {
//     event_handlers[event_type].push_back(callback);
// }

// void InputManager::remove_event_handler(int event_type, Callback callback) {
//     auto handlers = &event_handlers[event_type];
//     auto has_func = std::find(handlers->begin(), handlers->end(), callback);
//     if(has_func == handlers->end()) /* callback not found */ return;
//     event_handlers[event_type].erase(has_func);
// }

InputManagerException::InputManagerException(const char* message) {
    msg = message;
}

const char* InputManagerException::what() {
    return msg;
}

LinuxInputManager::LinuxInputManager() {
    const char* dev = "/dev/input/by-path/platform-i8042-serio-0-event-kbd";
    fd = open(dev, O_RDONLY);
    if(fd == -1) {
        throw InputManagerException("Cannot open device (keyboard)");
    }
}

LinuxInputManager::~LinuxInputManager() {
    close(fd);
}

int LinuxInputManager::convert_key(int key) {
    switch (key)
    {
    case KEY_A:
        return IM_A;
    case KEY_W:
        return IM_W;
    case KEY_S:
        return IM_S;
    case KEY_D:
        return IM_D;
    case KEY_Q:
        return IM_Q;
    case KEY_ENTER:
        return IM_ENTER;
    case KEY_SPACE:
        return IM_SPACE;
    case KEY_UP:
        return IM_UP_ARROW;
    case KEY_DOWN:
        return IM_DOWN_ARROW;
    case KEY_LEFT:
        return IM_LEFT_ARROW;
    case KEY_RIGHT:
        return IM_RIGHT_ARROW;
    default:
        return -1; // undefined
    }
}

void LinuxInputManager::handle() {
    n = read(fd, &ev, sizeof ev);
    if (n == (ssize_t)-1) {     
        if (errno != EINTR)
            throw InputManagerException("Cannot read file");
    } else if (n != sizeof ev) {
        throw InputManagerException("I/O error");
    }
    if (ev.type == EV_KEY && ev.value >= 0 && ev.value <= 2) {
        if(ev.value == 0){ 
            // key released
            release_key(convert_key(ev.code));
        } else if (ev.value == 1) {
            // key pressed
            press_key(convert_key(ev.code));
        } else if(ev.value == 2) {
            // key repeated event
            // nothing.
        }
    }
}