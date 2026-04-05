#include "../include/renderer.hpp"

FrameUnit::FrameUnit(char ch, color* bg, color* fg) : char_(ch), bg(bg), fg(fg) {}
FrameUnit::FrameUnit(char ch, color* bg) : FrameUnit(ch, bg, nullptr) {}
FrameUnit::FrameUnit(char ch) : FrameUnit(ch, nullptr, nullptr) {}

FrameUnit::~FrameUnit() {}

void FrameUnit::merge(const FrameUnit& other) {
    if(other.char_ != DEFAULT_FRAME_UNIT_CHAR && other.char_ != this->char_) {
        this->char_ = other.char_;
    }
    if(other.bg != nullptr) {
        if(this->bg == nullptr) this->bg = new color {};
        *(this->bg) = *(other.bg);
    }
    if(other.fg != nullptr) {
        if(this->fg == nullptr) this->fg = new color {};
        *(this->fg) = *(other.fg);
    }
}

void FrameUnit::reset() {
    char_ = DEFAULT_FRAME_UNIT_CHAR;
    if(bg) delete bg;
    if(fg) delete fg;
    bg = nullptr;
    fg = nullptr;
}

std::string FrameUnit::compile() {
    std::stringstream ss;
    ss << std::noskipws;
    if(fg) {
        ss << "\033[38:2::" << fg->r << ":"<< fg->g << ":"<< fg->b << "m";
    }
    if(bg) {
        ss << "\033[48:2::" << bg->r << ":" << bg->g << ":" << bg->b << "m";
    }
    if(!bg && !fg) {
        ss << "\033[m";
    }
    ss << char_;
    std::string t = ss.str();
    return ss.str();
}

Screen::Screen(unsigned int w, unsigned int h) {
    this->f_width = w;
    this->f_height = h;
    f_buffer.resize(w * h);
    // f_buffer = new FrameUnit[w * h]{};
}

Screen::~Screen() {
    // delete[] f_buffer;
    f_buffer.clear();
}

const FrameUnit* Screen::get_unit(unsigned int x, unsigned int y) const {
    if(x >= f_width || y >= f_height) return nullptr;
    return &f_buffer[x + y * f_width];
}

void Screen::set_unit(FrameUnit unit, unsigned int x, unsigned int y) {
    if(x >= f_width || y >= f_height) return;
    f_buffer[x + y * f_width] = unit;
}

void Screen::merge_unit(FrameUnit unit, unsigned int x, unsigned int y) {
    if(x >= f_width || y >= f_height) return;
    f_buffer[x + y * f_width].merge(unit);
}

void Screen::clear() {
    for(auto& unit: f_buffer) {
        // reset unit
        unit.reset();
    }
}

std::string Screen::render() {
    std::stringstream ss;
    ss << "\033[1;1H"; // set cursor to left corner
    for(unsigned int j = 0; j < f_height; j++) {
        ss << "\033[" << j << ";1H"; // Set cursor to new line
        for(unsigned int i = 0; i < f_width; i++) {
            // Compile the frame unit and add it to out string
            ss << f_buffer[i + j * f_width].compile();
        }
    }
    return ss.str();
}