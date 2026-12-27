#pragma once
#include "RawTerminal.h"
#include "constants.h"
#include <string_view>

using ExcerptLines = std::vector<std::string>;
namespace Display {

Canvas get_interface_canvas(
    RawTerminal&,
    const ExcerptLines&,
    App::MenuSelection = App::MenuSelection::fasttype
);

void render_screen_from_excerpt(
    RawTerminal& terminal,
    ExcerptLines& lines,
    const size_t current_idx = 0,
    std::string_view wrong_characters = ""
);

void render_excerpt_creation_screen(RawTerminal& terminal, ExcerptLines& lines);

void render_menu(
    RawTerminal& terminal, int selected_menu_item, std::string_view stats
);

void render_empty_line(RawTerminal& terminal);
void render_empty_to_next_line(RawTerminal& terminal);
void render_empty_to_end_of_screen(RawTerminal& terminal);

} // namespace Display
