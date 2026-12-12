#include "Canvas.h"
#include "RawTerminal.h"
#include "constants.h"
#include "data.h"
#include "render.h"
#include "resize.h"
#include <cerrno>
#include <gameplay.h>
#include <optional>
#include <poll.h>
#include <string>
#include <sys/poll.h>
#include <termios.h>
#include <unistd.h>

bool char_is_non_eot_control_code(char c) {
  if (c == 3 || c == 4) {
    throw CtrlCInterrupt{};
  }
  return c < 32;
}
bool char_is_spatial_control_code(char c) {
  switch (c) {
  case '\t':
  case '\n':
  case '\v':
  case '\f':
  case '\r':
    return true;
  default:
    return false;
  }
}

std::optional<std::string> get_input() {
  char buff[App::Constants::MAX_EXCERPT_LENGTH];
  ssize_t bytes{
    read(STDIN_FILENO, &buff, App::Constants::MAX_EXCERPT_LENGTH)
  };
  if (bytes == -1) {
    take_resize_flag();
    return std::nullopt;
  }
  std::string out{ buff, static_cast<size_t>(bytes) };
  std::replace_if(out.begin(), out.end(), char_is_spatial_control_code, ' ');
  std::erase_if(out, char_is_non_eot_control_code);

  return out;
}

std::optional<char> get_single_input() {
  int c;
  ssize_t bytes{ read(STDIN_FILENO, &c, 2) };
  if (bytes == -1 ||
      (c != '\n' && char_is_non_eot_control_code(static_cast<char>(c)))) {
    take_resize_flag();
    return std::nullopt;
  }
  if (bytes > 1) {
    tcflush(STDIN_FILENO, TCIFLUSH);
    return get_single_input();
  }
  return static_cast<char>(c);
}

bool stdin_contains_data() {
  pollfd pfd{};
  pfd.fd = STDIN_FILENO;
  pfd.events = POLLIN;

  int res{ poll(&pfd, 1, 0) };

  return res > 0 && (pfd.revents & POLLIN);
}

App::MenuSelection run_menu_selection(RawTerminal& terminal) {
  int selected_menu_item{ 0 };
  bool break_loop{ false };

  while (!break_loop) {
    Canvas c{ terminal.canvas() };
    Display::render_menu(c, selected_menu_item);
    terminal.display();
    std::optional<char> input{ get_single_input() };
    if (!input) {
      terminal.refresh_dims();
      continue;
    }
    switch (*input) {
    case 'k':
      if (selected_menu_item == 0) {
        selected_menu_item = App::menu_selection_items.size() - 1;
      } else {
        --selected_menu_item;
      }
      break;
    case 'j':
      if (selected_menu_item == App::menu_selection_items.size() - 1) {
        selected_menu_item = 0;
      } else {
        ++selected_menu_item;
      }
      break;
    case '\n':
      break_loop = true;
      break;
    }
  }
  return static_cast<App::MenuSelection>(selected_menu_item);
}

ExcerptLines split_excerpt(RawTerminal& terminal, std::string_view excerpt) {
  ExcerptLines out{};

  const int box_width{ static_cast<int>(
      terminal.width() * Display::Constants::EXCERPT_BOX_PCT_OF_SCREEN
  ) };
  constexpr int box_thinkness{ 1 };
  const int usable{ box_width - Display::Constants::EXCERPT_BOX_PADDING * 2 -
                    box_thinkness };
  if (usable <= 0) {
    return out;
  }
  const size_t max_width{ static_cast<size_t>(usable) };

  std::string line;
  line.reserve(max_width);

  size_t pos{ 0 };
  while (pos < excerpt.size()) {
    while (pos < excerpt.size() && excerpt[pos] == ' ') {
      ++pos;
    }
    if (pos >= excerpt.size()) {
      break;
    }

    size_t end{ excerpt.find(' ', pos) };
    if (end == std::string_view::npos)
      end = excerpt.size();

    std::string_view word{ excerpt.substr(pos, end - pos) };
    pos = end;

    const size_t needed{ line.empty() ? word.size()
                                      : line.size() + 1 + word.size() };
    if (needed > max_width && !line.empty()) {
      out.push_back(std::move(line));
      line.clear();
    }

    while (word.size() > max_width) {
      out.emplace_back(word.substr(0, max_width));
      word.remove_prefix(max_width);
    }

    if (!line.empty())
      line.push_back(' ');
    line.append(word);
  }

  if (!line.empty()) {
    out.push_back(std::move(line));
  }
  return out;
}

void run_fasttype_session(std::string_view excerpt, RawTerminal& terminal) {
  std::string wrong{};
  wrong.reserve(15);

  size_t current_idx{ 0 };
  while (current_idx < excerpt.size()) {
    ExcerptLines lines{ split_excerpt(terminal, excerpt) };
    Display::render_screen_from_excerpt(terminal, lines, current_idx, wrong);
    terminal.display();

    const char current_char{ excerpt[current_idx] };
    std::optional<char> input{ get_single_input() };
    if (!input) {
      terminal.refresh_dims();
      continue;
    }
    bool present_mistake{ !wrong.empty() };

    if (*input == App::Constants::BACKSPACE) { // backspace
      if (present_mistake) {
        wrong.pop_back();
      } else if (current_idx != 0) {
        --current_idx;
      }
    } else if (present_mistake || current_char != *input) {
      wrong.push_back(*input);
    } else {
      ++current_idx;
    }
  }
}

void run_enter_excerpt(RawTerminal& terminal) {
  std::string input{};
  input.reserve(App::Constants::MAX_EXCERPT_LENGTH);

  bool break_loop{ false };
  while (!break_loop) {
    ExcerptLines lines{ split_excerpt(terminal, input) };
    Display::render_excerpt_creation_screen(terminal, lines);
    terminal.display();

    std::optional<char> keystroke{ get_single_input() };
    if (!keystroke) {
      terminal.refresh_dims();
      continue;
    }
    switch (*keystroke) {
    case App::Constants::BACKSPACE:
      if (!input.empty()) {
        input.pop_back();
      }
      break;
    case '\n':
    case '\x1B':
      break_loop = true;
      break;
    default:
      if (input.size() < App::Constants::MAX_EXCERPT_LENGTH) {
        input.push_back(*keystroke);
      }
    }
  }
  clean_excerpt(input);
  write_excerpt_to_db(input);
}
