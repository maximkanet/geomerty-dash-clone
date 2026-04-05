#include "../include/renderer.hpp"

FrameUnit::FrameUnit(char ch, color* bg, color* fg, unsigned int x, unsigned int y)
    : m_char(ch), m_bg_ptr(bg), m_fg_ptr(fg), m_x(x), m_y(y) {}

FrameUnit::FrameUnit(char ch, color* bg, unsigned int x, unsigned int y) 
    : FrameUnit(ch, bg, nullptr, x, y) {}

FrameUnit::FrameUnit(char ch, unsigned int x, unsigned int y) 
    : FrameUnit(ch, nullptr, nullptr, x, y) {}

FrameUnit::~FrameUnit() {}

void FrameUnit::set_x(int x)
{
    m_x = x;
}

void FrameUnit::set_y(int y)
{
    m_y = y;
}

void FrameUnit::set_position(int x, int y)
{
    m_x = x;
    m_y = y;
}

void FrameUnit::reset() {
    m_char = DEFAULT_FRAME_UNIT_CHAR;
    m_bg_ptr = nullptr;
    m_fg_ptr = nullptr;
}

void FrameUnit::set_bg(color* bg_ptr) {
    this->m_bg_ptr = bg_ptr;
}

void FrameUnit::set_fg(color* fg_ptr) {
    this->m_fg_ptr = fg_ptr;
}

void FrameUnit::set_char(char ch) {
    this->m_char = ch;
}

std::string FrameUnit::compile() const {
    std::string u;

    // Compile foreground color
    if (m_fg_ptr) {
        u += "\033[38:2::";
        u += std::to_string(m_fg_ptr->r);
        u += ":";
        u += std::to_string(m_fg_ptr->g);
        u += ":";
        u += std::to_string(m_fg_ptr->b);
        u += 'm';
    }

    // Compile background color
    if (m_bg_ptr) {
        u += "\033[48:2::";
        u += std::to_string(m_bg_ptr->r);
        u += ":";
        u += std::to_string(m_bg_ptr->g);
        u += ":";
        u += std::to_string(m_bg_ptr->b);
        u += 'm';
    }

    if (!m_fg_ptr && !m_bg_ptr) {
        u += "\033[0m";
    }

    u += m_char;

    return u;
}

std::string FrameUnit::compile_pos() const
{
    std::string pos = "\033[";
    pos += std::to_string(m_y + 1);
    pos += ';';
    pos += std::to_string(m_x + 1);
    pos += 'H';
    return pos;
}

bool FrameUnit::operator==(const FrameUnit& rhs) const {
    return m_x == rhs.m_x && m_y == rhs.m_y
        && m_char == rhs.m_char
        && m_fg_ptr == rhs.m_fg_ptr && m_bg_ptr == rhs.m_bg_ptr;
}

bool FrameUnit::operator!=(const FrameUnit& rhs) const {
    return !(*this == rhs);
}

FrameUnit& FrameUnit::operator=(const FrameUnit& rhs) {
    this->m_x = rhs.m_x;
    this->m_y = rhs.m_y;
    this->m_char = rhs.m_char;
    this->m_bg_ptr = rhs.m_bg_ptr;
    this->m_fg_ptr = rhs.m_fg_ptr;
    return *this;
}

FrameUnit& FrameUnit::operator+=(const FrameUnit& rhs) {
    this->m_char = rhs.m_char;
    if (rhs.m_bg_ptr) this->m_bg_ptr = rhs.m_bg_ptr;
    if (rhs.m_fg_ptr) this->m_fg_ptr = rhs.m_fg_ptr;
    return *this;
}

Frame::Frame(unsigned int w, unsigned int h) {
    this->m_width = w;
    this->m_height = h;
    for (size_t j = 0; j < h; j++) {
        for (size_t i = 0; i < w; i++) {
            m_buffer.push_back(FrameUnit(DEFAULT_FRAME_UNIT_CHAR, i, j));
        }
    }
}

Frame::~Frame() {}

void Frame::rect(unsigned int x, unsigned int y, unsigned int w, unsigned int h, char ch, color* bg, color* fg)
{
    for (size_t j = 0; j < h; j++) {
        size_t pos_y = y + j;
        if (pos_y > m_height - 1u) break;
        if (pos_y < 0) continue;
        for (size_t i = 0; i < w; i++) {
            size_t pos_x = x + i;
            if (pos_x > m_width - 1u) break;
            if (pos_x < 0) continue;
            size_t pos = pos_x + pos_y * m_width;
            FrameUnit* ptr = &m_buffer[pos];
            ptr->set_char(ch);
            ptr->set_bg(bg);
            ptr->set_fg(fg);
        }
    }
}

const FrameUnit* Frame::get_unit(unsigned int x, unsigned int y) const {
    if(x >= m_width || y >= m_height) return nullptr;
    return &m_buffer[x + y * m_width];
}

void Frame::clear() {
    for(auto& unit: m_buffer) {
        // reset unit
        unit.reset();
    }
}

unsigned int Frame::get_width() const
{
    return m_width;
}

unsigned int Frame::get_height() const
{
    return m_height;
}

std::vector<FrameUnit> Frame::get_buffer() const
{
    return m_buffer;
}

std::vector<FrameUnit> Frame::compare(const Frame& other) {
    if (m_width != other.m_width && m_height != other.m_height)
        throw std::exception("Frames must have same sizes");

    if (m_buffer.size() != m_width * m_height)
        throw std::exception("Buffer has another dimention");

    std::vector<FrameUnit> out;

    for (size_t j = 0; j < m_height; j++) {
        for (size_t i = 0; i < m_width; i++) {
            size_t pos = i + (m_width * j);
            if (m_buffer[pos] != other.m_buffer[pos]) {
                out.push_back(other.m_buffer[pos]);
            }
        }
    }
    return out;
}

void TerminalRenderer::set_width(unsigned int w)
{
    m_width = w;
}

void TerminalRenderer::set_height(unsigned int h)
{
    m_height = h;
}

TerminalRenderer::TerminalRenderer() : TerminalRenderer(0, 0) {}

TerminalRenderer::TerminalRenderer(unsigned int w, unsigned int h)
{
    this->set_width(w);
    this->set_height(h);
}

TerminalRenderer::~TerminalRenderer()
{
    if (m_current) delete m_current;
    if (m_prev) delete m_prev;
}

void TerminalRenderer::resize(unsigned int w, unsigned int h) {
    if (m_current) delete m_current;
    m_current = nullptr;
    this->set_width(w);
    this->set_height(h);
}

unsigned int TerminalRenderer::get_width() const {
    return m_width;
}

unsigned int TerminalRenderer::get_height() const {
    return m_height;
}

Frame* TerminalRenderer::new_frame()
{
    if (m_prev) delete m_prev;
    m_prev = m_current;
    m_current = new Frame(m_width, m_height);
    return m_current;
}

Frame* TerminalRenderer::get_current() const {
    return m_current;
}

void TerminalRenderer::render() {
    if (m_current == nullptr) return;

    std::stringstream ss;
    std::vector<FrameUnit> updated_units = m_prev != nullptr ? m_prev->compare(*m_current) : m_current->get_buffer();
    for (const FrameUnit& u : updated_units) {
        ss << u.compile_pos() << u.compile();
    }
    printf(ss.str().c_str());
}