#include "data.h"
#include "SQLiteCpp/Database.h"
#include <SQLiteCpp/Statement.h>
#include <chrono>
#include <sstream>

std::filesystem::path data_dir() {
  const char* xdg{ std::getenv("XDG_DATA_HOME") };
  if (xdg && *xdg) {
    return std::filesystem::path(xdg) / "fasttype";
  };
  const char* home{ std::getenv("HOME") };
  if (home && *home) {
    return std::filesystem::path(home) / ".local" / "share" / "fasttype";
  };

  return std::filesystem::path();
}

SQLite::Database get_db() {
  return SQLite::Database{ (data_dir() / "fasttype.db").string(),
                           SQLite::OPEN_READWRITE };
}

SQLite::Database init_db(const std::filesystem::path& data_dir) {
  SQLite::Database db{ (data_dir / "fasttype.db").string(),
                       SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE };

  db.exec(R"(
    CREATE TABLE IF NOT EXISTS entries (
      id          INTEGER PRIMARY KEY AUTOINCREMENT,
      word_count  INTEGER NOT NULL,
      text        TEXT    NOT NULL,
      ingest_ts  TEXT    NOT NULL DEFAULT (datetime('now', 'localtime'))
    )
  )");

  db.exec(R"(
    CREATE TABLE IF NOT EXISTS runs (
      id          INTEGER PRIMARY KEY AUTOINCREMENT,
      entry_id    INTEGER,
      finished_ts TEXT    NOT NULL DEFAULT (datetime('now', 'localtime')),
      wpm         REAL    NOT NULL,
      accuracy    REAL    NOT NULL,
      duration_ms INTEGER NOT NULL,

    FOREIGN KEY (entry_id) REFERENCES excerpts(id)
    )
  )");

  return db;
}

void clean_excerpt(std::string& str) {
  size_t i{};
  while ((i = str.find('\n')) != std::string::npos) {
    str.replace(i, 1, " ");
  }
  while ((i = str.find("  ")) != std::string::npos) {
    str.replace(i, 2, " ");
  }

  int spaces_to_strip_from_beginning{};
  for (auto it{ str.begin() }; it != str.end(); ++it) {
    if (*it != ' ') {
      break;
    }
    ++spaces_to_strip_from_beginning;
  }
  str.erase(str.begin(), str.begin() + spaces_to_strip_from_beginning);

  int spaces_to_strip_from_end{};
  for (auto it{ str.rbegin() }; it != str.rend(); ++it) {
    if (*it != ' ') {
      break;
    }
    ++spaces_to_strip_from_end;
  }
  str.erase(str.end() - spaces_to_strip_from_end, str.end());
}

void write_excerpt_to_db(const std::string& str) {
  if (str.empty()) {
    return;
  }
  int word_count{ static_cast<int>(std::count(str.begin(), str.end(), ' ')) +
                  1 };

  SQLite::Database db{ (data_dir() / "fasttype.db").string(),
                       SQLite::OPEN_READWRITE };

  SQLite::Statement insert{
    db, "INSERT INTO entries (word_count, text) VALUES (?, ?)"
  };
  insert.bind(1, word_count);
  insert.bindNoCopy(2, str);
  insert.exec();
}

double wpm(int word_count, int duration_ms) {
  return word_count / (duration_ms / 60'000.0);
}

void write_run_to_database(
    int entry_id, double wpm, double accuracy, int duration_ms
) {
  SQLite::Database db{ get_db() };

  constexpr std::string_view sql{ "INSERT INTO runs (entry_id, "
                                  "wpm, accuracy, duration_ms) "
                                  "VALUES (?, ?, ?, ?)" };
  SQLite::Statement insert{ db, sql.data() };
  insert.bind(1, entry_id);
  insert.bind(2, wpm);
  insert.bind(3, accuracy);
  insert.bind(4, duration_ms);

  insert.exec();
}

std::chrono::sys_seconds parse_sqlite_timestamp(
    const std::string& db_date_timestamp
) {
  std::istringstream stream{ db_date_timestamp };
  std::chrono::sys_seconds time_point{};

  stream >> std::chrono::parse("%F %T", time_point);
  return time_point;
}

TextEntry random_excerpt_from_db() {
  SQLite::Database db{ get_db() };

  SQLite::Statement query{ db,
                           "SELECT id, word_count, text, ingest_ts from "
                           "entries ORDER BY RANDOM() LIMIT 1;" };
  TextEntry t;
  if (query.executeStep()) {
    t.id = query.getColumn(0);
    t.word_count = query.getColumn(1);
    t.text = query.getColumn(2).getString();
    t.ingest_ts = parse_sqlite_timestamp(query.getColumn(3).getString());

    return t;
  }

  return TextEntry{};
}

PlayerStatline get_player_stats() {
  SQLite::Database db{ get_db() };
  constexpr std::string_view SQL{ "SELECT AVG(wpm), AVG(accuracy) FROM ("
                                  "  SELECT wpm, accuracy FROM runs "
                                  "  ORDER BY finished_ts DESC LIMIT 15"
                                  ");" };

  SQLite::Statement query{ db, SQL.data() };
  query.exec();

  PlayerStatline stats{};

  if (query.executeStep()) {
    double db_wpm{ (query.getColumn(0)) };
    double db_accuracy{ (query.getColumn(1)) };

    stats.average_wpm = std::format("{:.2f}", db_wpm);
    stats.average_accuracy = std::format("{:.2f}", db_accuracy);
  }

  return stats;
}
