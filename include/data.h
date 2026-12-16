#pragma once
#include "SQLiteCpp/Database.h"
#include <SQLiteCpp/SQLiteCpp.h>
#include <chrono>
#include <filesystem>
#include "constants.h"

struct PlayerStatline {
  std::string average_wpm{ "Unknown" };
  std::string average_accuracy{ "Unknown" };
};

struct TextEntry {
  static constexpr int DEFAULT_ENTRY_ID{ 0 };

  int id{ DEFAULT_ENTRY_ID };
  int word_count{ App::Constants::default_entry_word_count };
  std::string text{ App::Constants::default_entry };
  std::chrono::sys_seconds ingest_ts{};
};

struct Run {
  int id{};
  int entry_id{};
  int duration_ms{};
  double wpm{};
  double accuracy{};
  std::chrono::sys_seconds finished_ts{};
  bool random_run{};
};

std::filesystem::path data_dir();
SQLite::Database init_db(const std::filesystem::path&);
SQLite::Database get_db();

double wpm(int word_count, int duration_ms);

void clean_excerpt(std::string& str);
void write_excerpt_to_db(const std::string&);
void write_run_to_database(
    int entry_id, double wpm, double accuracy, int duration_ms
);
PlayerStatline get_player_stats();
std::chrono::sys_seconds parse_sqlite_timestamp(const std::string&);
TextEntry random_excerpt_from_db();
