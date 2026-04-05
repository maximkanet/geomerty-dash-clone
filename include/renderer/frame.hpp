#ifndef RENDERER_FRAME_HPP // include guard
#define RENDERER_FRAME_HPP
#include <vector>

#include "frame_unit.hpp"
#include "image.hpp"

/**
 * Class represents single frame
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
    void rect(unsigned int x, unsigned int y, unsigned int w, unsigned int h, char ch, color bg, color fg);

    /**
     * Draw image
     */
    void draw_image(unsigned int x, unsigned int y, std::shared_ptr<Image> img);

    /**
     * Set text
     */
    void set_text(unsigned int x, unsigned int y, std::string text);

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
#endif //! RENDERER_FRAME_HPP