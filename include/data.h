#pragma once
#include "SQLiteCpp/Database.h"
#include <SQLiteCpp/SQLiteCpp.h>
#include <filesystem>

std::filesystem::path data_dir();
SQLite::Database init_db(std::filesystem::path);

void clean_excerpt(std::string &str);
void write_excerpt_to_db(const std::string &);
std::string random_excerpt_from_db(std::filesystem::path);
