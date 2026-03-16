#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <algorithm>
// #include <fmt/core.h>

// using namespace std;


std::string trim(const std::string &line)
{
  const char *WHITESPACE = " \t\v\r\n";
  size_t start = line.find_first_not_of(WHITESPACE);
  size_t end = line.find_last_not_of(WHITESPACE);
  return start == end ? std::string() : line.substr(start, end - start + 1);
}

std::vector<std::string> split(std::string command)
{
  std::vector<std::string> cmds;
  std::string cmd = "";

  for (char c : command)
  {
    if (c == ' ')
    {
      if (!cmd.empty())
      {
        cmds.push_back(cmd);
        cmd.clear();
      }
    }
    else
    {
      cmd += c;
    }
  }

  if (!cmd.empty())
  {
    cmds.push_back(cmd);
  }
  return cmds;
}

bool parse_cmd(std::string cmd)
{
  if (cmd == "exit")
  {
    exit(0);
  }
  else if (cmd.substr(0, 4) == "echo")
  {
    std::cout << "say: " << cmd.substr(5) << std::endl;
  }

  return false;
}

int main()
{
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  // fmt::print("Hello World!\n");

  // const char *builtins[] = {"exit", "echo", "help"};
  const std::string builtins[] = {"exit", "echo", "help"};
  size_t size = sizeof(builtins) / sizeof(builtins[0]);

  while (true)
  {
    std::cout << "$ ";

    // read
    std::string command;
    std::getline(std::cin, command);

    std::vector<std::string> commands = split(command);

    if (commands.empty())
    {
      continue;
    }

    command = trim(command);

    // int cmd_valid = parse_cmd(command);
    bool is_builtin = (std::find(builtins, builtins + size, command) != size + builtins);

    // eval
    if (!is_builtin)
    {
      // print
      std::cout << command << ": command not found" << std::endl;
    }

    // loop
  }
}
