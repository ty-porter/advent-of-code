#pragma once
#include "../common/aoc.hpp"

namespace day03 {

size_t gkey(size_t x, size_t y) {
  return (x << 8) | y;
}

long squares(std::set<size_t>& grid, size_t n, size_t max_rot) {
  size_t squares = 0;

  for (size_t square = 1; square < n; square++) {
    for (size_t y = 0; y < n - square; y++) {
      for (size_t x = 0; x < n - square; x++) {
        for (size_t rot = 0; rot < std::min(square, max_rot); rot++) {
          // Top left corner
          if (grid.find(gkey(x + rot, y)) == grid.end()) { continue; }
          // Bottom left corner
          if (grid.find(gkey(x, y + square - rot)) == grid.end()) { continue; }
          // Top right corner
          if (grid.find(gkey(x + square, y + rot)) == grid.end()) { continue; }
          // Bottom right corner
          if (grid.find(gkey(x + square - rot, y + square)) == grid.end()) { continue; }

          squares++;
        }
      }
    }
  }

  return squares;
}

void run(const std::string& input_file = "03/prompt.txt") {
  auto lines = AOC::read_lines(input_file);

  std::set<size_t> grid;
  size_t n = lines.size();

  for (size_t y = 0; y < n; y++) {
    for (size_t x = 0; x < n; x++) {
      if (lines[y][x] == '#') {
        // assumes that the grid never exceeds an 8 bit number (255)
        grid.insert(gkey(x, y));
      }
    }
  }

  long p1_result = squares(grid, n, 1);
  std::cout << "Part 1: " << p1_result << std::endl;

  long p2_result = squares(grid, n, n);
  std::cout << "Part 2: " << p2_result << std::endl;
}

} // namespace day03
