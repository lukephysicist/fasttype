#pragma once
#include <termios.h>
#include <vector>
#include "Canvas.h"

std::string to_utf8(char32_t cp);

class RawTerminal {
  struct CursorDisplayOptions {
    bool cursor_visibility{ false };
    int cursor_x{};
    int cursor_y{};
  };

  termios _old_settings{};
  termios _new_settings{};

  int _width{ 80 };
  int _height{ 24 };
  CursorDisplayOptions _cursor_post_display_config{};
  std::vector<TerminalChar> _front{};

public:
  std::vector<TerminalChar> _back{};
  RawTerminal();
  ~RawTerminal();

  void refresh_dims();
  void render_cursor_location(int x, int y);
  void render_cursor_invisible() {
    _cursor_post_display_config.cursor_visibility = false;
  }
  void display();

  int width() const { return _width; }
  int height() const { return _height; }
  size_t screen_size() const { return static_cast<size_t>(_width * _height); }
  Canvas canvas();

  RawTerminal(RawTerminal&) = delete;
  RawTerminal& operator=(RawTerminal&) = delete;
  RawTerminal(RawTerminal&&) = delete;
};

void append_to_string(
    const TerminalChar&, std::string&, int& text_color, int& background_color
);

std::string to_utf8(char32_t cp);
