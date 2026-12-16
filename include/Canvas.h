#pragma once
#include <vector>
#include "constants.h"

namespace DC = Display::Constants;

struct TerminalChar {
  char32_t ch{ ' ' };
  int foreground{ DC::TEXT_DEFAULT_COLOR };
  int background{ DC::BACKGROUND_DEFAULT_COLOR };
  bool bold{ false };
  bool italic{ false };

  bool operator==(const TerminalChar&) const = default;
};

TerminalChar default_char(const char ch);
TerminalChar default_char(const char32_t ch);
TerminalChar correct_char(const char ch);
TerminalChar correct_char(const char32_t ch);
TerminalChar incorrect_char(const char ch);
TerminalChar incorrect_char(const char32_t ch);

struct Rect {
  int x, y, w, h;
};

struct Coordinate {
  int x, y;
};

class Canvas {
  std::vector<TerminalChar>& _buffer;
  int _screen_width;
  Rect _abs_bounds;

public:
  Canvas(std::vector<TerminalChar>& buf, int screen_width, Rect space);

  int width() const { return _abs_bounds.w; }
  int height() const { return _abs_bounds.h; }

  void put(int x, int y, const TerminalChar& c);
  void text(
      int x,
      int y,
      std::string_view s,
      int text_color = DC::TEXT_DEFAULT_COLOR,
      int background_color = DC::BACKGROUND_DEFAULT_COLOR
  );
  void text_centered(
      int y,
      std::string_view s,
      int text_color = DC::TEXT_DEFAULT_COLOR,
      int background_color = DC::BACKGROUND_DEFAULT_COLOR
  );
  void fill(TerminalChar c);
  void box(
      int foreground = DC::TEXT_DEFAULT_COLOR,
      int background = DC::BACKGROUND_DEFAULT_COLOR
  );

  Canvas sub(const Rect& r) const;
  Coordinate to_abs(Coordinate);
};

int centered_start(int outer_size, int inner_size);
