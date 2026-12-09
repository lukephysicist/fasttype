#pragma once
#include "RawTerminal.h"
#include <Canvas.h>
#include <constants.h>
#include <gameplay.h>
#include <optional>
#include <render.h>
#include <resize.h>
#include <unistd.h>

std::optional<char> get_single_input();
std::optional<char> get_single_input();
bool stdin_contains_data();

App::MenuSelection run_menu_selection(RawTerminal& terminal);
ExcerptLines split_excerpt(RawTerminal& terminal, std::string_view excerpt);

void run_fasttype_session(std::string_view excerpt, RawTerminal& terminal);
void run_enter_excerpt(RawTerminal&);
