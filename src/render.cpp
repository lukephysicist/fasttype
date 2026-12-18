#include "render.h"
#include "Canvas.h"
#include "RawTerminal.h"
#include "constants.h"
#include "data.h"
#include <cstddef>
#include <format>
#include <string_view>

namespace DC = Display::Constants;

namespace Display {

Canvas get_interface_canvas(
    RawTerminal& terminal,
    const ExcerptLines& lines,
    App::MenuSelection interface
) {
  Canvas entire_screen{ terminal.canvas() };

  const int box_width{
    static_cast<int>(terminal.width() * DC::EXCERPT_BOX_PCT_OF_SCREEN)
  };
  const int n_lines{ static_cast<int>(lines.size()) };
  const int box_height{ n_lines + 2 };
  const int box_corner_x{ centered_start(entire_screen.width(), box_width) };
  const int box_corner_y{ centered_start(entire_screen.height(), box_height) };

  if (interface == App::MenuSelection::enter_excerpt) {
    const int text_y{ std::max(0, box_corner_y - 1) };
    entire_screen.text(
        box_corner_x, text_y, App::Constants::EXCERPT_CREATION_INSTRUCTIONS
    );
  }

  Canvas visible_box{
    entire_screen.sub({ box_corner_x, box_corner_y, box_width, box_height })
  };
  visible_box.box();

  return visible_box.sub(
      { 1 + DC::EXCERPT_BOX_PADDING * 2,
        1 + DC::EXCERPT_BOX_PADDING,
        visible_box.width() - DC::EXCERPT_BOX_PADDING,
        visible_box.height() - 2 }
  );
}

void render_screen_from_excerpt(
    RawTerminal& terminal,
    ExcerptLines& lines,
    const size_t current_idx,
    std::string_view wrong_characters
) {

  Canvas excerpt_text_box{ get_interface_canvas(terminal, lines) };

  size_t excerpt_idx{ 0 };
  for (size_t line_idx{}; line_idx < lines.size(); ++line_idx) {
    std::string_view line{ lines[line_idx] };
    for (size_t char_idx{}; char_idx < line.size(); ++char_idx) {
      const int x{ static_cast<int>(char_idx) };
      const int y{ static_cast<int>(line_idx) };
      if (excerpt_idx < current_idx) {
        excerpt_text_box.put(x, y, correct_char(line[char_idx]));
      } else if (
          !wrong_characters.empty() &&
          excerpt_idx < current_idx + wrong_characters.size()
      ) {
        excerpt_text_box.put(x, y, incorrect_char(line[char_idx]));
      } else {
        excerpt_text_box.put(x, y, default_char(line[char_idx]));
      }

      if (excerpt_idx == current_idx) {
        Coordinate term_abs{ excerpt_text_box.to_abs({ x, y }) };
        terminal.render_cursor_location(term_abs.x, term_abs.y);
      }

      ++excerpt_idx;
    }
    ++excerpt_idx;
  }
}

void render_excerpt_creation_screen(
    RawTerminal& terminal, ExcerptLines& lines
) {
  Canvas excerpt_text_box{
    get_interface_canvas(terminal, lines, App::MenuSelection::enter_excerpt)
  };
  size_t n_lines{ lines.size() };

  for (size_t line{}; line < n_lines; ++line) {
    excerpt_text_box.text(
        0, static_cast<int>(line), lines[line], DC::TEXT_CORRECT_COLOR
    );
  }

  if (!lines.empty()) {
    int cavas_cursor_x{ static_cast<int>(lines.back().size()) };
    int canvas_cursor_y{ n_lines ? static_cast<int>(n_lines) - 1 : 0 };
    Coordinate term_abs{
      excerpt_text_box.to_abs({ cavas_cursor_x, canvas_cursor_y })
    };
    terminal.render_cursor_location(term_abs.x, term_abs.y);
  } else {
    terminal.render_cursor_invisible();
  }
}

void render_menu(RawTerminal& terminal, int selected_menu_item) {
  Canvas canvas{ terminal.canvas() };

  int y_level{ static_cast<int>(
      centered_start(canvas.height(), App::menu_selection_items.size())
  ) };

  for (size_t menu_item_idx{}; menu_item_idx < App::menu_selection_items.size();
       ++menu_item_idx) {
    int color{ menu_item_idx == static_cast<size_t>(selected_menu_item)
                   ? DC::TEXT_CORRECT_COLOR
                   : DC::TEXT_DEFAULT_COLOR };

    std::string_view menu_item_text{ App::menu_selection_items[menu_item_idx] };
    std::string text_line{
      std::format("{}. {}", menu_item_idx + 1, menu_item_text)
    };
    canvas.text_centered(y_level, text_line, color);
    ++y_level;
  }

  // const int bottom_y{ canvas.height() };
  // PlayerStatline stats{ get_player_stats() };
  // const std::string stat_display{ std::format(
  //     "Average Accuracy: {}  Average WPM:{}",
  //     stats.average_accuracy,
  //     stats.average_wpm
  // ) };
  // canvas.text(Constants::STATLINE_LEFT_PADDING, bottom_y, stat_display);
  //
  // terminal.render_cursor_invisible();
}

} // namespace Display
