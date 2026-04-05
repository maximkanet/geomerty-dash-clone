#include <iostream>

/**
 * Frame unit. (Pixel, but in terminal)
 */
class FrameUnit {
    int x, y;
    char content = '\0';
    int background_color = 0;
    int foreground_color = 255;
public:
    FrameUnit(char ch, int x, int y);
    void set_color(int val);
    void set_bg_color(int val);

    /**
     * Get string with position cursor ...
     */
    char* compile();

    bool operator==(FrameUnit& fu);
    bool operator!=(FrameUnit& fu);
};

/**
 * Frame
 */
class Frame {
    int width, height;
    char** buffer;
    /**
     * 0 - rendered
     * 1 - prepared
     * 2 - in progress
     */
    int status;
public:
    ~Frame();
    void render();
    bool prepared();
    bool render_complete();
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
    Frame* current, prev;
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