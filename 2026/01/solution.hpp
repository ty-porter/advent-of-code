#pragma once
#include "../common/aoc.hpp"

namespace day01 {

long part1(const std::vector<std::string>& lines) {
  std::map<std::string, int> counter;

  for (const auto &line : lines) {
    if (counter.find(line) == counter.end()) {
      counter[line] = 0;
    }

    counter[line]++;
  }

  std::vector<std::pair<std::string, int>> counts;

  for (const auto &entry : counter) {
    counts.push_back(std::pair(entry.first, entry.second));
  }

  std::sort(counts.begin(), counts.end(), [](const std::pair<std::string, int> &a, const std::pair<std::string, int> &b) {
    return a.second > b.second;
  });

  int acc = 1;

  for (size_t i = 0; i < 3; i++) {
    acc *= std::stoi(counts[i].first);
  }

  return acc;
}

long part2(const std::vector<std::string>& lines) {
  std::map<std::string, int> counter;

  for (const auto &line : lines) {
    if (counter.find(line) == counter.end()) {
      counter[line] = 0;
    }

    counter[line]++;
  }

  std::vector<std::pair<std::string, int>> counts;

  for (const auto &entry : counter) {
    counts.push_back(std::pair(entry.first, entry.second));
  }

  std::sort(counts.begin(), counts.end(), [](const std::pair<std::string, int> &a, const std::pair<std::string, int> &b) {
    return a.second < b.second;
  });

  int acc = 1;

  for (size_t i = 0; i < 3; i++) {
    acc *= std::stoi(counts[i].first);
  }

  return acc;
}

void run(const std::string& input_file = "01/prompt.txt") {
  auto lines = AOC::read_lines(input_file);

  long p1_result = part1(lines);
  std::cout << "Part 1: " << p1_result << std::endl;

  long p2_result = part2(lines);
  std::cout << "Part 2: " << p2_result << std::endl;
}

} // namespace day01
