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

void InputManager::add_event_handler(int event_type, Callback callback) {
    event_handlers[event_type].push_back(callback);
}

void InputManager::remove_event_handler(int event_type, Callback callback) {
    auto handlers = &event_handlers[event_type];
    auto has_func = std::find(handlers->begin(), handlers->end(), callback);
    if(has_func == handlers->end()) /* callback not found */ return;
    event_handlers[event_type].erase(has_func);
}

void InputManager::handle() {

}