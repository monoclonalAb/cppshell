// copyright 2026 <eric zheng>

#pragma once

#include <optional>
#include <string>
#include <vector>

void repl_loop();

std::optional<std::string> repl_read_line();

std::vector<std::string> repl_split_line(const std::string &line);

void repl_execute();
