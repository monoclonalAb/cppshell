// copyright 2026 <eric zheng>

#pragma once

#include <optional>
#include <string>
#include <vector>

void repl_loop();

std::optional<std::string> repl_read_line();

std::vector<std::string> repl_split_line(const std::string &line);

bool repl_launch(std::vector<std::string> &args);

bool repl_execute(std::vector<std::string> &args);

bool builtin_cd(const std::vector<std::string> &args);

bool builtin_help(const std::vector<std::string> &args);

bool builtin_exit(const std::vector<std::string> &args);
