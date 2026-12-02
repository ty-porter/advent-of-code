#pragma once
#include "../common/aoc.hpp"

namespace day02 {

static const std::string RAINBOW = "roygbv";

long part1(const std::string& program) {
  size_t cur = 0;
  size_t travelled = 0;

  for (size_t i = 0; i < program.size(); i++) {
    size_t nxt = RAINBOW.find(program[i]);
    
    if (nxt == cur) { travelled += RAINBOW.size(); }
    if (nxt > cur)  { travelled += nxt - cur; }
    if (nxt < cur)  { travelled += RAINBOW.size() - cur + nxt; }

    cur = nxt;
  }

  return travelled;
}

long part2(const std::string& program) {
  std::map<char, size_t> counts;

  for (const char c : program) {
    if (counts.find(c) == counts.end()) {
      counts[c] = 0;
    }

    counts[c]++;
  }

  size_t travelled = 0;
  std::string pattern = RAINBOW;

  do {
    std::string prog;
    prog.reserve(program.size());

    for (const char c : pattern) {
      std::string sequence = std::string(counts[c], c);

      prog += sequence;
    }

    travelled = std::max(travelled, static_cast<size_t>(part1(prog)));
  } while (std::next_permutation(pattern.begin(), pattern.end()));

  return travelled;
}

void run(const std::string& input_file = "02/prompt.txt") {
  auto line = AOC::read_file(input_file);

  long p1_result = part1(line);
  std::cout << "Part 1: " << p1_result << std::endl;

  long p2_result = part2(line);
  std::cout << "Part 2: " << p2_result << std::endl;
}

} // namespace day02
