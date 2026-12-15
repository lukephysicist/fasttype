#pragma once
#include "RawTerminal.h"
#include "data.h"
#include <Canvas.h>
#include <constants.h>
#include <exception>
#include <gameplay.h>
#include <optional>
#include <render.h>
#include <resize.h>
#include <unistd.h>

class CtrlCInterrupt : std::exception {};

bool char_is_prohibited_control_code(char c);
bool char_is_non_eot_control_code(char c);
bool char_is_spatial_control_code(char c);
std::optional<char> get_single_input();
std::optional<std::string> get_input();
bool stdin_contains_data();

App::MenuSelection run_menu_selection(RawTerminal& terminal);
ExcerptLines split_excerpt(RawTerminal& terminal, std::string_view excerpt);

void run_fasttype_session(const TextEntry&, RawTerminal& terminal);
void run_enter_excerpt(RawTerminal&);
