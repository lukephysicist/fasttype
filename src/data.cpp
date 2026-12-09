#include "data.h"
#include "SQLiteCpp/Database.h"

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

SQLite::Database init_db(
    std::filesystem::path data_dir
) {
  SQLite::Database db{ (data_dir / "fasttype.db").string(),
                       SQLite::OPEN_READWRITE | SQLite::OPEN_CREATE };

  db.exec(R"(
    CREATE TABLE IF NOT EXISTS excerpts (
      id          INTEGER PRIMARY KEY AUTOINCREMENT,
      text        TEXT    NOT NULL,
      source      TEXT    NOT NULL,
      entered_ts  TEXT    NOT NULL DEFAULT (datetime('now'))
    )
  )");

  db.exec(R"(
    CREATE TABLE IF NOT EXISTS runs (
      id          INTEGER PRIMARY KEY AUTOINCREMENT,
      excerpt_id  INTEGER,
      finished_ts TEXT    NOT NULL DEFAULT (datetime('now')),
      wpm         REAL    NOT NULL,
      accuracy    REAL    NOT NULL,
      duration_ms INTEGER NOT NULL,

    FOREIGN KEY (excerpt_id) REFERENCES excerpts(id)
    )
  )");

  return db;
}
