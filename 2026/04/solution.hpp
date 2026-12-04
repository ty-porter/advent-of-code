#pragma once
#include "../common/aoc.hpp"

namespace day04 {

enum PatternState { 
  VALID,
  INVALID,
  IMPOSSIBLE
};

static const std::string RAINBOW = "roygbv";

PatternState pattern_valid(const std::string_view barcode, const std::string_view pattern) {
  std::string qualified_pattern = std::string(pattern);

  for (size_t i = 0; i < barcode.length(); i++) {
    char bc = barcode[i], pc = pattern[i % pattern.size()];

    if (bc == '?') { continue; }

    if (bc != pc) {
      if (i < pattern.size()) {
        return PatternState::INVALID;
      }

      return PatternState::IMPOSSIBLE;
    }
  }

  return PatternState::VALID;
}

size_t instructions(const std::string_view barcode) {
  auto length_comp = [](const std::string& a, const std::string& b) {
    return a.size() > b.size();
  };

  std::priority_queue<std::string, std::vector<std::string>, decltype(length_comp)> pq(length_comp);

  for (char c : RAINBOW) {
    std::string pattern = "";
    pattern += c;
    pq.push(pattern);
  }

  while (!pq.empty()) {
    std::string pattern = pq.top();
    pq.pop();

    PatternState ps;
    if ((ps = pattern_valid(barcode, pattern)) == PatternState::VALID) {
      // std::cout << "Barcode: " << barcode << ", pattern: " << pattern << std::endl;
      return pattern.length();
    }

    if (pattern.size() < barcode.size()) {
      for (char c : RAINBOW) {
        std::string new_pattern = std::string(pattern);
        new_pattern += c;
        pq.push(new_pattern);
      }
    }
  }

  return 0;
}

long part1(const std::vector<std::string>& barcodes) {
  size_t total = 0;

  for (const auto& barcode : barcodes) {
    total += instructions(barcode);
  }

  return total;
}

long part2(const std::vector<std::string>& lines) {
  std::string barcode = "";

  for (const auto& line : lines) {
    barcode += line;
  }

  return instructions(barcode);
}

void run(const std::string& input_file = "04/prompt.txt") {
  auto lines = AOC::read_lines(input_file);

  long p1_result = part1(lines);
  std::cout << "Part 1: " << p1_result << std::endl;

  long p2_result = part2(lines);
  std::cout << "Part 2: " << p2_result << std::endl;
}

} // namespace day04
