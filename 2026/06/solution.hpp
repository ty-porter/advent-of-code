#pragma once
#include "../common/aoc.hpp"

namespace day06 {

using AdjacencyList = std::map<long, std::set<long>>;

const long SUPER_SINK = -1;

void BFS(long start, const AdjacencyList& graph, std::map<long, size_t>& distances) {
  std::queue<long> queue;
  distances = {{start, 0}};

  queue.push(start);

  while (!queue.empty()) {
    long node = queue.front(); queue.pop();

    for (long next : graph.at(node)) {
      if (distances.emplace(next, distances[node] + 1).second) {
        queue.push(next);
      }
    }
  }
}

long part1(const AdjacencyList& _grid) {
  AdjacencyList grid(_grid);

  for (const auto& [node, adj] : grid) {
    if (adj.size() < 4) {
      grid[node].emplace(SUPER_SINK);
      grid[SUPER_SINK].emplace(node);
    }
  }

  std::map<long, size_t> distances;
  BFS(SUPER_SINK, grid, distances);

  long best = -1;
  size_t best_distance = 0;

  for (const auto& [node, distance] : distances) {
    if (best_distance < distance) {
      best = node;
      best_distance = distance;
    }
  }

  return best;
}

long part2(const AdjacencyList& grid) {
  UNUSED(grid);

  return 0;
}

void run(const std::string& input_file = "06/prompt.txt") {
  auto lines = AOC::read_lines(input_file);
  AdjacencyList grid;

  for (const auto& line : lines) {
    size_t delim = line.find('-');
    long src = std::stol(line.substr(0, delim));

    size_t pos = delim + 1;
    while (1) {
      long tgt = 0;
      size_t comma = line.find(',', pos);

      if (comma == std::string::npos) {
        tgt = std::stol(line.substr(pos));
        grid[src].emplace(tgt);
        grid[tgt].emplace(src);
        break;
      }

      tgt = std::stol(line.substr(pos, comma - pos));
      grid[src].emplace(tgt);
      grid[tgt].emplace(src);
      pos = comma + 1;
    }
  }

  long p1_result = part1(grid);
  std::cout << "Part 1: " << p1_result << std::endl;

  long p2_result = part2(grid);
  std::cout << "Part 2: " << p2_result << std::endl;
}

} // namespace day06
