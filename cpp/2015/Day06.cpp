/* C++ application to workout the AoC 2015 day 06 problem. */
#include <fstream>
#include <iostream>
#include <regex>
#include <string>

#include "common.hpp"

/**
 * struct used to decode a string into an instruction
 */
struct Instruction {
  enum Action { TurnOn, TurnOff, Toggle, Unknown };
  Action action;
  std::pair<int, int> start, end;

 public:
  Instruction(Action action, std::pair<int, int> start, std::pair<int, int> end)
      : action(action), start(start), end(end){};
  Instruction() : action(Unknown){};
};

/**
 * a struct to hold the state of lights in a grid 0..999, 0..999 using abool
 */
struct Grid {
  bool lights[1000][1000] = {{false}};
};

struct AnalogGrid {
  int lights[1000][1000] = {{0}};
};

/**
 * decode the given string returning the instruction using the following
 * template turn off 199,133 through 461,193 toggle 322,558 through 977,958 turn
 * on 226,196 through 599,390
 */
Instruction decode(std::string s) {
  std::regex re{
      "(turn on|turn off|toggle) ([0-9]+),([0-9]+) through ([0-9]+),([0-9]+)"};
  std::smatch match;
  if (std::regex_match(s, match, re)) {
    if (match[1] == "turn on")
      return {Instruction{
          Instruction::Action::TurnOn,
          std::make_pair(std::stoi(match[2]), std::stoi(match[3])),
          std::make_pair(std::stoi(match[4]), std::stoi(match[5]))}};
    if (match[1] == "turn off")
      return {Instruction{
          Instruction::Action::TurnOff,
          std::make_pair(std::stoi(match[2]), std::stoi(match[3])),
          std::make_pair(std::stoi(match[4]), std::stoi(match[5]))}};
    if (match[1] == "toggle")
      return {Instruction{
          Instruction::Action::Toggle,
          std::make_pair(std::stoi(match[2]), std::stoi(match[3])),
          std::make_pair(std::stoi(match[4]), std::stoi(match[5]))}};
  };
  return {Instruction{}};
}

bool Day06_first_solution(std::fstream& file) {
  std::cout << "First Solution" << std::endl;
  std::string line;
  Grid grid;
  while (std::getline(file, line)) {
    // std::cout << line << std::endl;

    Instruction instruction = decode(line);
    switch (static_cast<Instruction::Action>(instruction.action)) {
      case Instruction::TurnOff:
        for (int i = instruction.start.first; i <= instruction.end.first; i++) {
          for (int j = instruction.start.second; j <= instruction.end.second;
               j++) {
            grid.lights[i][j] = false;
          }
        }
        break;
      case Instruction::TurnOn:
        for (int i = instruction.start.first; i <= instruction.end.first; i++) {
          for (int j = instruction.start.second; j <= instruction.end.second;
               j++) {
            grid.lights[i][j] = true;
          }
        }
        break;
      case Instruction::Toggle:
        for (int i = instruction.start.first; i <= instruction.end.first; i++) {
          for (int j = instruction.start.second; j <= instruction.end.second;
               j++) {
            grid.lights[i][j] = !grid.lights[i][j];
          }
        }
        break;
      case Instruction::Unknown:
        std::cout << " Oops! ";
    }
  }
  // loop through the grid counting the true values
  int count = 0;
  for (int i = 0; i < 1000; i++) {
    for (int j = 0; j < 1000; j++) {
      if (grid.lights[i][j]) {
        count++;
      }
    }
  }

  std::cout << "Lights on is " << count << std::endl;
  return true;
}

bool Day06_second_solution(std::fstream& file) {
  std::cout << "Second Solution" << std::endl;

  std::string line;
  AnalogGrid* grid = new AnalogGrid;
  while (std::getline(file, line)) {
    // std::cout << line << std::endl;

    Instruction instruction = decode(line);
    switch (static_cast<Instruction::Action>(instruction.action)) {
      case Instruction::TurnOff:
        for (int i = instruction.start.first; i <= instruction.end.first; i++) {
          for (int j = instruction.start.second; j <= instruction.end.second;
               j++) {
            grid->lights[i][j] -= 1;
            if (grid->lights[i][j] < 0) {
              grid->lights[i][j] = 0;
            }
          }
        }
        break;
      case Instruction::TurnOn:
        for (int i = instruction.start.first; i <= instruction.end.first; i++) {
          for (int j = instruction.start.second; j <= instruction.end.second;
               j++) {
            grid->lights[i][j] += 1;
          }
        }
        break;
      case Instruction::Toggle:
        for (int i = instruction.start.first; i <= instruction.end.first; i++) {
          for (int j = instruction.start.second; j <= instruction.end.second;
               j++) {
            grid->lights[i][j] += 2;
          }
        }
        break;
      case Instruction::Unknown:
        std::cout << " Oops! ";
        break;
    }
  }
  // loop through the grid counting the true values
  int count = 0;
  for (int i = 0; i < 1000; i++) {
    for (int j = 0; j < 1000; j++) {
      count += grid->lights[i][j];
    }
  }
  std::cout << "Lights on is " << count << std::endl;

  return true;
}

/**
 * The main function of the C++ program.
 *
 * @param argc the number of command-line arguments
 * @param argv an array of command-line arguments
 * @return the exit status of the program
 */
int main(void) {
  // open the file data/Day06.txt
  std::fstream file("../data/Day06.txt", std::ios::in);
  if (!file) {
    std::cout << "Error opening file" << std::endl;
    return 1;
  } else {
    std::cout << "Opened file\n";
    Day06_first_solution(file);
    file.clear();
    file.seekg(0, std::ios::beg);
    if (!file.fail()) {
      Day06_second_solution(file);
      file.close();
    }

    return 0;
  }
}