#pragma once
#include "../common/aoc.hpp"
#include <unordered_set>

namespace day03 {

size_t gkey(size_t x, size_t y) {
  return (x << 8) | y;
}

std::pair<size_t, size_t> squares(std::unordered_set<size_t>& grid, size_t n) {
  std::pair<size_t, size_t> counts;

  auto has = [&](int x, int y) {
    return x >= 0 && y >= 0 && x < static_cast<int>(n) && y < static_cast<int>(n) && grid.count(gkey(x, y)) > 0;
  };

  for (const auto& a : grid) {
    for (const auto& b : grid) {
      if (a == b) { continue; }
      int ax, ay, bx, by, dx, dy;

      ax = a >> 8;
      ay = a & 0xff;

      bx = b >> 8;
      by = b & 0xff;

      dx = bx - ax;
      dy = by - ay;

      if (has(bx - dy, by + dx) && has(ax - dy, ay + dx)) {
        counts.second++;

        if (dx == 0 || dy == 0) { counts.first++; }
      }
    }
  }

  counts.first /= 4;
  counts.second  /= 4;

  return counts;
}

void run(const std::string& input_file = "03/prompt.txt") {
  auto lines = AOC::read_lines(input_file);

  std::unordered_set<size_t> grid;
  size_t n = lines.size();

  for (size_t y = 0; y < n; y++) {
    for (size_t x = 0; x < n; x++) {
      if (lines[y][x] == '#') {
        // assumes that the grid never exceeds an 8 bit number (255)
        grid.insert(gkey(x, y));
      }
    }
  }

  std::pair<size_t, size_t> counts = squares(grid, n);
  std::cout << "Part 1: " << counts.first << std::endl;
  std::cout << "Part 2: " << counts.second << std::endl;
}

} // namespace day03
