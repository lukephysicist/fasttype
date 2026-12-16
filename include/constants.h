#pragma once
#include <array>
#include <cstddef>
#include <format>
#include <string_view>

namespace Display {
namespace Constants {

static constexpr int TEXT_CORRECT_COLOR{ 6 };
static constexpr int TEXT_DEFAULT_COLOR{ 7 };
static constexpr int TEXT_WRONG_COLOR{ 9 };
static constexpr int BACKGROUND_DEFAULT_COLOR{ 0 };
static constexpr int BACKGROUND_HIGHLIGHT_COLOR{ 8 };
static constexpr int BACKGROUND_WRONG_COLOR{ 8 };
static constexpr int DARK_HIGHLIGHT_COLOR{ 12 };

static constexpr int EXCERPT_BOX_PADDING{ 1 };
static constexpr double EXCERPT_BOX_PCT_OF_SCREEN{ .40 };
static constexpr int STATLINE_LEFT_PADDING{ 10 };

} // namespace Constants

} // namespace Display

namespace App {
namespace Constants {

static constexpr size_t MAX_EXCERPT_LENGTH{ 750 };
static const std::string EXCERPT_CREATION_INSTRUCTIONS{ std::format(
    "Enter your passage and press <ENTER> to submit. Max {} characters",
    MAX_EXCERPT_LENGTH
) };

static constexpr char BACKSPACE{ 127 };
static constexpr char ESCAPE{ 27 };

static constexpr std::string_view default_entry{
  "Either there are no fasttype entries or the fetch for an entry failed. As "
  "such, you are now typing this lovely piece of text. May beautiful songs "
  "warm your heart, may strong relationships mend your pain, may your powerful "
  "will leave your mark in its wake. Amor fati, carpe "
  "diem, we da best music."
};

static constexpr int default_entry_word_count{ 54 };

} // namespace Constants

enum MenuSelection {
  fasttype,
  enter_excerpt,
  exit,

  n_menu_options
};

static constexpr std::array<std::string_view, 3> menu_selection_items{ {
    "Fasttype",
    "Create Entry",
    "Exit",
} };

static_assert(n_menu_options == menu_selection_items.size());

} // namespace App
