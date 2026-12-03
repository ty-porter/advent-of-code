#pragma once
#include "../common/aoc.hpp"

namespace day03 {

size_t gkey(size_t x, size_t y) {
  return (x << 8) | y;
}

long squares(std::set<size_t>& grid, size_t n, bool aligned) {
  size_t count = 0;

  auto has = [&](size_t x, size_t y) {
    return x >= 0 && y >= 0 && x < n && y < n && grid.count(gkey(x, y)) > 0;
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

      if (aligned && dx != 0 && dy != 0) { continue; }

      if (has(bx - dy, by + dx) && has(ax - dy, ay + dx)) { count++; }
    }
  }

  return count / 4;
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

  long p1_result = squares(grid, n, true);
  std::cout << "Part 1: " << p1_result << std::endl;

  long p2_result = squares(grid, n, false);
  std::cout << "Part 2: " << p2_result << std::endl;
}

} // namespace day03
