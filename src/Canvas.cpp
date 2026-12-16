#include "Canvas.h"
#include "constants.h"

TerminalChar default_char(const char32_t ch) {
  return { ch, DC::TEXT_DEFAULT_COLOR, DC::BACKGROUND_DEFAULT_COLOR };
}
TerminalChar default_char(const char ch) {
  char32_t casted{ static_cast<char32_t>(ch) };
  return { casted, DC::TEXT_DEFAULT_COLOR, DC::BACKGROUND_DEFAULT_COLOR };
}
TerminalChar correct_char(const char32_t ch) {
  return { ch, DC::TEXT_CORRECT_COLOR, DC::BACKGROUND_DEFAULT_COLOR };
}
TerminalChar correct_char(const char ch) {
  char32_t casted{ static_cast<char32_t>(ch) };
  return { casted, DC::TEXT_CORRECT_COLOR, DC::BACKGROUND_DEFAULT_COLOR };
}
TerminalChar incorrect_char(const char32_t ch) {
  return { ch, DC::TEXT_WRONG_COLOR, DC::BACKGROUND_WRONG_COLOR };
}
TerminalChar incorrect_char(const char ch) {
  char32_t casted{ static_cast<char32_t>(ch) };
  return { casted, DC::TEXT_WRONG_COLOR, DC::BACKGROUND_WRONG_COLOR };
}

Canvas::Canvas(
    std::vector<TerminalChar>& buffer, int screen_width, Rect abs_bounds
)
    : _buffer{ buffer }, _screen_width{ screen_width },
      _abs_bounds{ abs_bounds } {}

void Canvas::put(int x, int y, const TerminalChar& c) {
  if (x < 0 || y < 0 || x > _abs_bounds.w || y > _abs_bounds.h) {
    return;
  }
  int x_abs{ x + _abs_bounds.x };
  int y_abs{ y + _abs_bounds.y };

  size_t index{ static_cast<size_t>(y_abs * _screen_width + x_abs) };
  _buffer[index] = c;
}

void Canvas::text(
    int x, int y, std::string_view s, int text_color, int background_color
) {
  for (char c : s) {
    TerminalChar ch{ static_cast<char32_t>(c), text_color, background_color };
    put(x++, y, ch);
  }
}

void Canvas::text_centered(
    int y, std::string_view s, int text_color, int background_color
) {
  int x{ centered_start(width(), static_cast<int>(s.size())) };
  text(x, y, s, text_color, background_color);
}

Canvas Canvas::sub(const Rect& r) const {

  Rect abs{ _abs_bounds.x + r.x, _abs_bounds.y + r.y, r.w, r.h };

  int x1 = std::max(abs.x, _abs_bounds.x);
  int y1 = std::max(abs.y, _abs_bounds.y);
  int x2 = std::min(abs.x + abs.w, _abs_bounds.x + _abs_bounds.w);
  int y2 = std::min(abs.y + abs.h, _abs_bounds.y + _abs_bounds.h);

  Rect new_r{ x2 <= x1 || y2 <= y1 ? Rect{ x1, y1, 0, 0 }
                                   : Rect{ x1, y1, x2 - x1, y2 - y1 } };
  return Canvas{ _buffer, _screen_width, new_r };
}

void Canvas::box(int foreground, int background) {
  // top line
  put(1, 1, TerminalChar{ U'╭', foreground, background });
  for (int col{ 2 }; col < _abs_bounds.w; ++col) {
    put(col, 1, TerminalChar{ U'─', foreground, background });
  }
  put(_abs_bounds.w, 1, TerminalChar{ U'╮', foreground, background });

  // vertical side bounds
  for (int row{ 2 }; row < _abs_bounds.h; ++row) {
    TerminalChar vert{ U'│', foreground, background };
    put(1, row, vert);
    put(_abs_bounds.w, row, vert);
  }

  // bottom line
  put(1, _abs_bounds.h, TerminalChar{ U'╰', foreground, background });
  for (int col{ 2 }; col < _abs_bounds.w; ++col) {
    put(col, _abs_bounds.h, TerminalChar{ U'─', foreground, background });
  }
  put(_abs_bounds.w,
      _abs_bounds.h,
      TerminalChar{ U'╯', foreground, background });
}

Coordinate Canvas::to_abs(Coordinate c) {
  return Coordinate{
    c.x + _abs_bounds.x,
    c.y + _abs_bounds.y,
  };
}

int centered_start(int outer_size, int inner_size) {
  return outer_size > inner_size ? (outer_size - inner_size) / 2 : 0;
}
