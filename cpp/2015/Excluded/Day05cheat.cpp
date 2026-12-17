#include <stdarg.h>

#include <algorithm>
#include <array>
#include <cstdarg>
#include <fstream>
#include <functional>  // for std::hash
#include <iomanip>
#include <iostream>
#include <map>  // for std::map
#include <string>
#include <utility>  // for std::pair
#include <vector>

std::array<char, 5> VOWELS = {'a', 'e', 'i', 'o', 'u'};
std::array<std::string, 4> BAD_STRINGS = {"ab", "cd", "pq", "xy"};

enum Status { nice, naughty };

Status nice_or_naughty(const std::string *s) {
  // nonoverlapping pairs
  bool pairs = false;
  for (size_t i = 0; i < s->size() - 1; i++) {
    // look for another pair in the rest of the string
    for (size_t j = i + 2; j < s->size() - 1; j++) {
      if (s[i] == s[j] && s[i + 1] == s[j + 1]) {
        pairs = true;
        // if we've already found one, no need to keep looping
        break;
      }
    }
  }
  if (!pairs) {
    return naughty;
  }

  // repeating letter with one letter inbetween
  for (size_t i = 0; i < s->size() - 2; i++) {
    if (s[i] == s[i + 2]) {
      // if we've gotten here, we've already passed the first test,
      // so we can go right ahead and return nice
      return nice;
    }
  }

  return naughty;
}

int main() {
  std::fstream finput{"../data/Day05.txt", std::ios::in};

  std::string line;
  int nice_count = 0;

  while (std::getline(finput, line)) {
    // skip empty lines
    if (line.size() == 0) {
      continue;
    }

    if (nice_or_naughty(&line) == nice) {
      nice_count++;
    }
  }

  std::cout << nice_count << " nice strings" << std::endl;

  return 0;
}