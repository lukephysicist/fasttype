#include "RawTerminal.h"
#include "SQLiteCpp/Database.h"
#include "constants.h"
#include "data.h"
#include <RawTerminal.h>
#include <filesystem>
#include <fstream>
#include <gameplay.h>
#include <iostream>
#include <sstream>

int main() {
  std::filesystem::path data_directory{ data_dir() };
  if (data_directory.empty()) {
    std::cout
        << "ERR: 'HOME' or 'XDG_DATA_HOME' environment variable must be set"
        << '\n';
    return 1;
  }
  std::filesystem::create_directories(data_directory);
  SQLite::Database db{ init_db(data_directory) };

  RawTerminal terminal{};
  bool exit_application{ false };

  while (!exit_application) {
    App::MenuSelection selection{ run_menu_selection(terminal) };

    std::ostringstream excerpt;
    std::ifstream file(App::Constants::QUOTE_FILEPATH.data(), std::ios::binary);
    excerpt << file.rdbuf();
    switch (selection) {
      using enum App::MenuSelection;
    case fasttype:
      run_fasttype_session(excerpt.str(), terminal);
      break;
    case enter_excerpt:
      run_enter_excerpt(terminal);
      break;
    case exit:
      exit_application = true;
      break;
    default:
      break;
    }
  }

  return 0;
}
