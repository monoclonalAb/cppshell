// copyright 2026 <eric zheng>

#include "shell.hpp"
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include <unordered_map>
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
    // status = repl_execute(args);
  } while (status);

  return;
}

std::optional<std::string> repl_read_line() {
  std::string buffer;
  if (!std::getline(std::cin, buffer)) {
    if (!std::cin.eof()) {
      std::cerr << "cppshell: readline\n";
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

using BuiltinFn = bool (*)(const std::vector<std::string> &);

bool builtin_cd(const std::vector<std::string> &args) {
  int n{static_cast<int>(args.size())};

  if (n == 1) {
    const char *home{std::getenv("HOME")};
    if (!home) {
      std::cerr << "cppshell: no HOME directory set\n";
      return true;
    }
    if (chdir(home) == -1) {
      perror("cppshell");
    }
  } else if (n == 2) {
    if (chdir(args[1].c_str()) == -1) {
      perror("cppshell");
    }
  } else {
    std::cerr << "cppshell: too many arguments\n";
  }

  return true;
}

static const std::unordered_map<std::string_view, BuiltinFn> builtins{
    {"cd", builtin_cd}};
