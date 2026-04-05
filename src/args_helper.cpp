#define _ARGS_H ::args_helper::
#define _ARGS_H_BEGIN namespace args_helper {
#define _ARGS_H_END }

_ARGS_H_BEGIN // namespace begin

class iterator {
    char** current_option_ptr = nullptr;
    char** find_next() {
        return nullptr;
    }
public:
    iterator(char** _argv_ptr) {
        current_option_ptr = _argv_ptr;
    }
    bool eq(const char* option) {
        return false;
    }

    iterator& operator++() {
        auto next = this->find_next();
        if(next != nullptr) {
            
        }
        return *this;
    }

    iterator& operator++(int) {
        iterator* ptr = this;
        ++(*this);
        return *ptr;
    }
};

int argc = 0;
char** argv_ptr = nullptr;
iterator* my_iter = nullptr;

/**
 * Initialize arguments array
 */
void init(int _argc, char** _argv) {
    _ARGS_H argc = _argc;
    _ARGS_H argv_ptr = _argv;
}

/**
 * Returns true if the arguments empty, false otherwise
 */
bool empty() {
    return _ARGS_H argc > 0 && _ARGS_H argv_ptr != nullptr;
}

/**
 * Returns true if the arguments not empty, false otherwise
 */
bool has_args() {
    return !empty();
}

iterator* begin() {
    return new iterator(argv_ptr);
}

iterator* end() {
    return nullptr;
}

/**
 * Clear memory
 */
void clear() {
    // clear iterator if has been created
}

_ARGS_H_END // namespace end