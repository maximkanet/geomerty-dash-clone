#include <iostream>
#include <sstream>
#include <vector>

#define DEFAULT_FRAME_UNIT_CHAR ' '

/**
 * Pixel color
 */
struct color {
    short r = 0, g = 0, b = 0;
};

/**
 * Frame unit. (Pixel, but in terminal)
 */
class FrameUnit {
    char char_ = DEFAULT_FRAME_UNIT_CHAR;
    color* fg = nullptr;
    color* bg = nullptr;
public:

    /**
     * Construct new FrameUnit
     */
    FrameUnit(char ch, color* bg, color* fg);

    /**
     * Construct new FrameUnit
     */
    FrameUnit(char ch, color* bg);

    /**
     * Construct new FrameUnit
     */
    FrameUnit(char ch = DEFAULT_FRAME_UNIT_CHAR);

    /**
     * FrameUnit destructor
     */
    ~FrameUnit();

    /**
     * Merge two units without blending
     */
    void merge(const FrameUnit& other);

    /**
     * Set default values to frame unit
     */
    void reset();

    /**
     * Compile unit to ascii escape sequence
     */
    std::string compile();

    bool operator==(const FrameUnit& rhs) const;
    bool operator!=(const FrameUnit& rhs) const;
};

/**
 * Class represents virtual screen
 */
class Screen {
    // Frame width and height
    unsigned int f_width, f_height;
    // Frame buffer
    std::vector<FrameUnit> f_buffer;
public:
    /**
     * Create screen
     */
    Screen(unsigned int w, unsigned int h);

    /**
     * Clear buffer
     */
    ~Screen();

    /**
     * Get frame unit
     */
    const FrameUnit* get_unit(unsigned int x, unsigned int y) const;

    /**
     * Set unit
     */
    void set_unit(FrameUnit unit, unsigned int x, unsigned int y);

    /**
     * Merge unit from buffer in x, y with unit from arguments 
     */
    void merge_unit(FrameUnit unit, unsigned int x, unsigned int y);

    /**
     * Clear screen
     */
    void clear();

    /**
     * Get prepared for render string
     */
    std::string render();
};

class Element {
    std::pair<int, int> pos;
};

class FrameBuilder {
public:
    void set_text(const char* text, std::pair<int, int> pos, int width, bool word_wrap = false);
};

/**
 * Terminal renderer
 * 
 * Manage frames (build and render them)
 */
class TerminalRenderer {
    Screen* current_frame, prev;
public:

    // get_frame_builder();

    /**
     * Set renderer width
     */
    void set_width(int new_w);

    /**
     * Set renderer height
     */
    void set_height(int new_h);

    /**
     * Get renderer width
     */
    int get_width() const;

    /**
     * Get renderer height
     */
    int get_height() const;

    /**
     * Show frame in output stream 
     */
    void render(std::ostream& os);
};