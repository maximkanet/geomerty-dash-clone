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
    unsigned int m_x = 0, m_y = 0;
    char m_char = DEFAULT_FRAME_UNIT_CHAR;
    color* m_fg_ptr = nullptr;
    color* m_bg_ptr = nullptr;
public:

    /**
     * Construct new FrameUnit
     */
    FrameUnit(char ch, color* bg, color* fg, unsigned int x, unsigned int y);

    /**
     * Construct new FrameUnit
     */
    FrameUnit(char ch, color* bg, unsigned int x, unsigned int y);

    /**
     * Construct new FrameUnit
     */
    FrameUnit(char ch, unsigned int x, unsigned int y);

    /**
     * FrameUnit destructor
     */
    ~FrameUnit();

    /**
     * Set x axis
     */
    void set_x(int x);

    /**
     * Set y axis
     */
    void set_y(int y);

    /**
     * Set position
     */
    void set_position(int x, int y);

    /**
     * Set default values to frame unit
     */
    void reset();

    /**
     * Set background color pointer
     */
    void set_bg(color* color);

    /**
     * Set background color pointer
     */
    void set_fg(color* color);

    /**
     * Set background color pointer
     */
    void set_char(char ch);

    /**
     * Compile unit to ascii escape sequence
     */
    std::string compile() const;

    /**
     * Compile cursor movement
     */
    std::string compile_pos() const;

    bool operator==(const FrameUnit& rhs) const;
    bool operator!=(const FrameUnit& rhs) const;

    FrameUnit& operator=(const FrameUnit& rhs);
    FrameUnit& operator+=(const FrameUnit& rhs);
};

/**
 * Class represents virtual screen
 */
class Frame {
    // Frame width and height
    unsigned int m_width, m_height;
    // Frame buffer
    std::vector<FrameUnit> m_buffer;
public:

    /**
     * Create screen
     */
    Frame(unsigned int w, unsigned int h);

    /**
     * Clear buffer
     */
    ~Frame();

    /**
     * Create rectangle
     */
    void rect(unsigned int x, unsigned int y, unsigned int w, unsigned int h, char ch, color* bg, color* fg);

    /**
     * Get frame unit
     */
    const FrameUnit* get_unit(unsigned int x, unsigned int y) const;

    /**
     * Clear screen
     */
    void clear();

    /**
     * Get width
     */
    unsigned int get_width() const;

    /**
     * Get height
     */
    unsigned int get_height() const;

    /**
     * Get frame buffer
     */
    std::vector<FrameUnit> get_buffer() const;

    /**
     * Compare two frames and get frame units that differ
     */
    std::vector<FrameUnit> compare(const Frame& other);
};

/**
 * Terminal renderer
 * 
 * Manage frames (build and render them)
 */
class TerminalRenderer {
    unsigned int m_width, m_height;
    Frame* m_current = nullptr;
    Frame* m_prev = nullptr;
    
    /**
     * Set renderer width
     */
    void set_width(unsigned int w);

    /**
     * Set renderer height
     */
    void set_height(unsigned int h);

public:

    /**
     * Create new terminal renderer
     */
    TerminalRenderer();

    /**
     * Create new terminal renderer by w - width, h - height
     */
    TerminalRenderer(unsigned int w, unsigned int h);

    /**
     * Destruct terminal renderer
     */
    ~TerminalRenderer();

    /**
     * Resize screen
     */
    void resize(unsigned int w, unsigned int h);

    /**
     * Get renderer width
     */
    unsigned int get_width() const;

    /**
     * Get renderer height
     */
    unsigned int get_height() const;

    /**
     * Create new frame
     */
    Frame* new_frame();

    /**
     * Get current frame
     */
    Frame* get_current() const;

    /**
     * Show frame in output stream 
     */
    void render();
};