#pragma once
#include "../common/aoc.hpp"

namespace day02 {

static const std::string RAINBOW = "roygbv";
typedef std::map<char, std::map<char, int>> DistanceMap;

long part1(const std::string& program, DistanceMap& distances) {
  char cur = 'r';
  size_t travelled = 0;

  for (size_t i = 0; i < program.size(); i++) {
    char nxt = program[i];
    travelled += distances.at(cur).at(nxt);
    cur = nxt;
  }

  return travelled;
}

long part2(const std::string& program, DistanceMap& distances) {
  std::map<char, size_t> counts;

  for (const char c : program) { counts[c]++; }

  size_t travelled = 0;
  std::string pattern;

  // Sneaky, handle missing colors
  for (const auto& entry : counts) { pattern += entry.first; }

  do {
    size_t candidate = static_cast<size_t>(part1(pattern, distances));

    for (const auto& c : counts) {
      candidate += (6 * (c.second - 1));
    }

    travelled = std::max(travelled, candidate);
  } while (std::next_permutation(pattern.begin(), pattern.end()));

  return travelled;
}

void run(const std::string& input_file = "02/prompt.txt") {
  std::map<char, std::map<char, int>> distances;

  for (size_t i = 0; i < RAINBOW.size(); i++) {
    for (size_t j = 0; j < RAINBOW.size(); j++) {
      if (i == j) { distances[RAINBOW[i]][RAINBOW[j]] = RAINBOW.size(); }
      if (j > i)  { distances[RAINBOW[i]][RAINBOW[j]] = j - i; }
      if (j < i)  { distances[RAINBOW[i]][RAINBOW[j]] = RAINBOW.size() - i + j; }
    }
  }

  auto line = AOC::read_file(input_file);

  long p1_result = part1(line, distances);
  std::cout << "Part 1: " << p1_result << std::endl;

  long p2_result = part2(line, distances);
  std::cout << "Part 2: " << p2_result << std::endl;
}

} // namespace day02
