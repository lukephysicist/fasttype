#include "data.h"
#include "SQLiteCpp/Database.h"
#include "constants.h"
#include <SQLiteCpp/Statement.h>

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

SQLite::Database init_db(std::filesystem::path data_dir) {
  SQLite::Database db{ (data_dir / "fasttype.db").string(),
                       SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE };

  db.exec(R"(
    CREATE TABLE IF NOT EXISTS entries (
      id          INTEGER PRIMARY KEY AUTOINCREMENT,
      text        TEXT    NOT NULL,
      entered_ts  TEXT    NOT NULL DEFAULT (datetime('now'))
    )
  )");

  db.exec(R"(
    CREATE TABLE IF NOT EXISTS runs (
      id          INTEGER PRIMARY KEY AUTOINCREMENT,
      entry_id  INTEGER,
      finished_ts TEXT    NOT NULL DEFAULT (datetime('now')),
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

  SQLite::Database db{ (data_dir() / "fasttype.db").string(),
                       SQLite::OPEN_READWRITE };

  SQLite::Statement insert{ db, "INSERT INTO entries (text) VALUES (?)" };
  insert.bindNoCopy(1, str);
  insert.exec();
}

std::string random_excerpt_from_db(std::filesystem::path data_dir) {
  SQLite::Database db{ (data_dir / "fasttype.db").string(),
                       SQLite::OPEN_READONLY };

  SQLite::Statement query{
    db, "SELECT text from entries ORDER BY RANDOM() LIMIT 1;"
  };
  if (query.executeStep()) {
    return query.getColumn(0).getString();
  }

  return std::string(App::Constants::no_entries_or_fail_text);
}
