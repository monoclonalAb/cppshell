// copyright 2026 <eric zheng>

#include "shell.hpp"
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

void repl_loop() {
  std::optional<std::string> line;
  std::vector<std::string> args;
  int status{};

  do {
    std::cout << "> ";
    if (!(line = repl_read_line())) {
      return;
    }
    args = repl_split_line(*line);
    // status = repl_execute(args);
  } while (status);

  return;
}

std::optional<std::string> repl_read_line() {
  std::string buffer;
  if (!std::getline(std::cin, buffer)) {
    if (!std::cin.eof()) {
      std::cerr << "readline\n";
    }
    return std::nullopt;
  }

  return buffer;
}

std::vector<std::string> repl_split_line(const std::string &line) {
  std::vector<std::string> tokens{};

  std::string token{};
  std::istringstream iss(line);
  while (iss >> token) {
    tokens.push_back(token);
  }

  return tokens;
}
