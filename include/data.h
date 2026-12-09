#pragma once
#include "SQLiteCpp/Database.h"
#include <filesystem>
#include <SQLiteCpp/SQLiteCpp.h>

std::filesystem::path data_dir();
SQLite::Database init_db(std::filesystem::path);
