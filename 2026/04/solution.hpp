#pragma once
#include "../common/aoc.hpp"

namespace day04 {

size_t pattern_size(const std::string_view barcode) {
  for (size_t pat = 1; pat < barcode.size(); pat++) {
    bool ok = true;

    for (size_t offset = 0; offset < pat; offset++) {
      char seen = '?';

      for (size_t i = offset; i < barcode.size(); i += pat) {
        char c = barcode[i];

        if (c == '?') continue;
        if (seen != '?' && c != seen) { ok = false; break; };

        seen = c;
      }
    }

    if (ok) {
      return pat;
    }
  }

  return barcode.size();
}

long part1(const std::vector<std::string>& barcodes) {
  size_t total = 0;

  for (const auto& barcode : barcodes) {
    total += pattern_size(barcode);
  }

  return total;
}

long part2(const std::vector<std::string>& lines) {
  std::string barcode = "";

  for (const auto& line : lines) {
    barcode += line;
  }

  return pattern_size(barcode);
}

void run(const std::string& input_file = "04/prompt.txt") {
  auto lines = AOC::read_lines(input_file);

  long p1_result = part1(lines);
  std::cout << "Part 1: " << p1_result << std::endl;

  long p2_result = part2(lines);
  std::cout << "Part 2: " << p2_result << std::endl;
}

} // namespace day04
