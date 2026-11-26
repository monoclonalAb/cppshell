// copyright 2026 <eric zheng>

#include "shell.hpp"
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

void repl_loop() {
  std::optional<std::string> line;
  std::vector<std::string> args;
  bool status{};

  do {
    std::cout << "> ";
    if (!(line = repl_read_line())) {
      return;
    }
    args = repl_split_line(*line);
    status = repl_launch(args);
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

bool repl_launch(std::vector<std::string> &args) {
  int status{};
  pid_t pid = fork();

  if (pid == 0) {
    std::vector<char *> argv;
    for (std::string &arg : args) {
      argv.push_back(arg.data());
    }
    argv.push_back(nullptr);

    status = execvp(argv[0], argv.data());

    if (status == -1) {
      perror("cppshell");
      _exit(EXIT_FAILURE);
    }
  } else if (pid < 0) {
    perror("cppshell");
  } else {
    do {
      waitpid(pid, &status, WUNTRACED);
    } while (!WIFEXITED(status) && !WIFSIGNALED(status));
  }

  return true;
}
