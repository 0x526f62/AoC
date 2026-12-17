/* C++ application to workout the AoC 2015 day xx problem. */
#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <string_view>
#include <type_traits>

#include "common.hpp"

/**
 * Checks if the given string contains at least three vowels.
 *
 * @param s The string to be checked.
 *
 * @return True if the string contains at least three vowels, false otherwise.
 *
 * @throws None
 */
bool containsThreeVowels(const std::string &s) {
  int count = 0;

  for (const char &c : s) {
    count += (c == 'a') ? 1 : 0;
    count += (c == 'e') ? 1 : 0;
    count += (c == 'i') ? 1 : 0;
    count += (c == 'o') ? 1 : 0;
    count += (c == 'u') ? 1 : 0;
  }
  std::cout << " " << count << " ";
  return (count >= 3);
}
bool containsDoubleLetter(const std::string &s) {
  for (size_t i = 0; i < s.size() - 1; i++) {
    if (s[i] == s[i + 1]) {
      std::cout << " " << s[i] << s[i + 1] << " ";
      return true;
    }
  }
  return false;
}
bool doesNotContainBadLetters(const std::string &s) {
  if (s.find("ab") != std::string::npos) {
    std::cout << " ab ";
    return false;
  };
  if (s.find("cd") != std::string::npos) {
    std::cout << " cd ";
    return false;
  };
  if (s.find("pq") != std::string::npos) {
    std::cout << " pq ";
    return false;
  };
  if (s.find("xy") != std::string::npos) {
    std::cout << " xy ";
    return false;
  };

  return true;
}

bool Day05_first_solution(std::fstream &file) {
  std::cout << "First Solution" << std::endl;
  std::string line;
  int nice = 0;
  int count = 0;
  while (std::getline(file, line)) {
    count = count + 1;
    if (containsThreeVowels(line) && containsDoubleLetter(line) &&
        doesNotContainBadLetters(line)) {
      std::cout << "** Good ** ";
      nice = nice + 1;
    }
    std::cout << line << std::endl;
  }
  std::cout << "Nice Lines " << nice << " of " << count << " with "
            << (count - nice) << " errors" << std::endl;
  return true;
}

/**
 * Checks if a given string contains two adjacent letters that are the same,
 * with exactly one letter in between them.
 *
 * @param s the input string to be checked
 *
 * @return true if the string contains two adjacent letters that are the same
 * with exactly one letter in between them, false otherwise
 *
 * @throws None
 */
bool containsSameLetterOneAway(const std::string &s) {
  for (size_t i = 0; i < s.size() - 2; i++) {
    if (s[i] == s[i + 2]) {
      std::cout << " " << s[i] << s[i + 1] << s[i + 2] << " ";
      return true;
    }
  }
  return false;
}

/**
 * Checks if the given string contains any pair of consecutive characters that
 * appear at least twice anywhere in the string.
 *
 * @param s the string to be checked
 *
 * @return true if a pair of characters appears twice consecutively, false
 * otherwise
 *
 * @throws None
 */
bool containsPairTwice(const std::string &s) {
  for (size_t i = 0; i < s.size() - 2; i++) {
    std::string sub = s.substr(i, 2);
    std::string end = s.substr(i + 2);

    if (end.find(sub) != std::string::npos) {
      // std::string mid = s.substr(i, end.find(sub) + 4);
      std::cout << " 2Sub:" << sub;
      return true;
    }
  }

  return false;
}

bool Day05_second_solution(std::fstream &file) {
  std::cout << "Second Solution" << std::endl;
  std::string line;
  int nice = 0;
  int count = 0;
  std::regex containstwopairs("([a-z][a-z]).*\1");
  std::regex containsameletteroneaway("([a-z])[a-z]/\1");
  std::regex both("^(?=(([a-z][a-z]).*\1))(?=(([a-z])[a-z]\1)).*$");
  while (std::getline(file, line)) {
    count = count + 1;

    if (containsPairTwice(line) && containsSameLetterOneAway(line)) {
      std::cout << "** Good ** ";
      nice = nice + 1;
      std::cout << line << std::endl;
    }
  }
  std::cout << "Nice Lines " << nice << " of " << count << " with "
            << (count - nice) << " errors" << std::endl;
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
  // open the file data/Day05.txt
  std::fstream file("../data/Day05.txt", std::ios::in);
  if (!file) {
    std::cout << "Error opening file" << std::endl;
    return 1;
  } else {
    std::cout << "Opened file\n";
    Day05_first_solution(file);
    file.clear();
    file.seekg(0, std::ios::beg);

    Day05_second_solution(file);
    file.close();
  }

  return 0;
}
