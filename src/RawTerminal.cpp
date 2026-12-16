#include "RawTerminal.h"
#include "resize.h"
#include <cassert>
#include <cstddef>
#include <format>
#include <iostream>
#include <sys/ioctl.h>
#include <unistd.h>

RawTerminal::RawTerminal() : _old_settings{}, _new_settings{} {
  using ui32 = u_int32_t;
  tcgetattr(STDIN_FILENO, &_old_settings);
  _new_settings = _old_settings;

  _new_settings.c_lflag &=
      ~(static_cast<ui32>(ECHO) | static_cast<ui32>(ICANON) |
        static_cast<ui32>(ISIG));
  // _new_settings.c_oflag &= ~(static_cast<ui32>(OPOST));
  _new_settings.c_cc[VTIME] = 0;
  _new_settings.c_cc[VMIN] = 1;
  _new_settings.c_cc[VMIN] = 1;

  tcsetattr(STDIN_FILENO, TCSAFLUSH, &_new_settings);

  std::cout << "\e[?1049h" // Alternate screen
            << "\033[?25l" // Hide cursor
            << std::flush;

  install_resize_handler();
  refresh_dims();
}

RawTerminal::~RawTerminal() {
  std::cout << "\e[0m";
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &_old_settings);
  std::cout << "\033[?25h" // Show cursor
            << "\e[?1049l" // Exit alternate screen
            << std::flush;
}

void RawTerminal::refresh_dims() {
  winsize win{};
  ioctl(STDOUT_FILENO, TIOCGWINSZ, &win);
  _width = win.ws_col;
  _height = win.ws_row;

  _back.clear();
  _front.clear();

  _back.resize(screen_size());
  _front.resize(screen_size());
  std::cout << "\e[2J\x1b[H";
}

void RawTerminal::render_cursor_location(int x, int y) {
  _cursor_post_display_config.cursor_visibility = true;
  _cursor_post_display_config.cursor_x = x;
  _cursor_post_display_config.cursor_y = y;
}

void RawTerminal::display() {
  std::string out{};
  out.reserve(8192);
  out += "\e[;H";

  int text_color{};
  int background_color{};
  int last_row{ -1 };
  int last_col{ -1 };

  for (size_t i{}; i < _back.size(); ++i) {
    if (_back[i] == _front[i]) {
      continue;
    }

    int row = static_cast<int>(i) / _width;
    int col = static_cast<int>(i) % _width;
    if (last_row != row || last_col + 1 != col) {
      out += std::format("\e[{};{}H", row + 1, col + 1);
    }
    append_to_string(_back[i], out, text_color, background_color);

    last_row = row;
    last_col = col;
  }
  std::swap(_front, _back);
  _back.clear();

  std::cout << out << "\e[" << _cursor_post_display_config.cursor_y + 1 << ';'
            << _cursor_post_display_config.cursor_x + 1 << 'H';

  if (_cursor_post_display_config.cursor_visibility) {
    std::cout << "\e[?25h\e[5 q";
  } else {
    std::cout << "\033[?25l";
  }
  std::cout << "\e[0m" << std::flush;
}

void append_to_string(
    const TerminalChar& ch,
    std::string& out,
    int& text_color,
    int& background_color
) {
  if (ch.foreground != text_color) {
    text_color = ch.foreground;
    out += std::format("\e[38;5;{}m", text_color);
  }
  if (ch.background != background_color) {
    background_color = ch.background;
    out += std::format("\e[48;5;{}m", background_color);
  }
  out += to_utf8(ch.ch);
}

std::string to_utf8(char32_t cp) {
  std::string result{};
  result.reserve(10);
  if (cp < 0x80) {
    result += static_cast<char>(cp);
  } else if (cp < 0x800) {
    result += static_cast<char>(0xC0 | (cp >> 6));
    result += static_cast<char>(0x80 | (cp & 0x3F));
  } else if (cp < 0x10000) {
    result += static_cast<char>(0xE0 | (cp >> 12));
    result += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
    result += static_cast<char>(0x80 | (cp & 0x3F));
  } else {
    result += static_cast<char>(0xF0 | (cp >> 18));
    result += static_cast<char>(0x80 | ((cp >> 12) & 0x3F));
    result += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
    result += static_cast<char>(0x80 | (cp & 0x3F));
  }
  return result;
}

Canvas RawTerminal::canvas() {
  size_t s_size{ screen_size() };
  _back.resize(s_size);
  _front.resize(s_size);
  return Canvas{ _back, _width, { 0, 0, _width, _height } };
}
