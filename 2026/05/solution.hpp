#pragma once
#include "../common/aoc.hpp"

namespace day05 {

constexpr long MAX_DISPLAY = 9999;

long press(const std::string& button, long display) {
  long original = display;
  long result = 0;

  if (button.find('*') == 0) {
    result = display * std::stol(button.substr(1));
  }
  else if (button.find('/') == 0) {
    result = display / std::stol(button.substr(1));
  }
  else if (button.find("oct") == 0) {
    long place = 1;

    while (display > 0) {
      result += (display % 8) * place;
      display /= 8;
      place *= 10;
    }
  }
  else if (button.find("bksp") == 0) {
    result = display / 10;
  }
  else if (button.find("->") != std::string::npos) {
    long src = std::stol(button.substr(0, 1));
    long tgt = std::stol(button.substr(3, 1));
    long digit;
    long place = 1;

    result = 0;

    do {
      digit = display % 10;

      if (digit == src) {
        result += tgt * place;
      } else {
        result += digit * place;
      }

      display /= 10;
      place *= 10;
    } while (display > 0);
  } else {
    result = display * 10 + std::stol(button.substr(0, 1));
  }

  if (result > MAX_DISPLAY) {
    return original;
  }

  return result;
}

long part1(const std::vector<std::string>& buttons) {
  std::set<long> seen;
  long sum = 0;

  for (const auto& b1 : buttons) {
    long r1 = press(b1, 0);
    seen.emplace(r1);
    for (const auto& b2 : buttons) {
      long r2 = press(b2, r1);
      seen.emplace(r2);
      for (const auto& b3: buttons) {
        long r3 = press(b3, r2);
        seen.emplace(r3);
      }
    }
  }

  for (long item : seen) {
    sum += item;
  }

  return sum;
}

long part2(const std::vector<std::string>& buttons) {
  std::set<long> seen;
  std::vector<long> queue;

  queue.emplace_back(0);

  long sum = 0;

  while (!queue.empty()) {
    long display = queue.back();
    queue.pop_back();

    for (const auto& button : buttons) {
      long result = press(button, display);

      if (seen.find(result) == seen.end()) {
        queue.emplace_back(result);
        seen.emplace(result);
      }
    }
  }

  for (long item : seen) {
    sum += item;
  }

  return sum;
}

void run(const std::string& input_file = "05/prompt.txt") {
  auto line = AOC::read_file(input_file);

  std::vector<std::string> buttons;

  size_t pos = 0;
  size_t cur = 0;

  while ((cur = line.find(' ', pos)) != std::string::npos) {
    buttons.push_back(line.substr(pos + 1, cur - pos - 2));
    pos = cur + 1;
  }

  buttons.push_back(line.substr(pos + 1, line.size() - pos - 2));

  long p1_result = part1(buttons);
  std::cout << "Part 1: " << p1_result << std::endl;

  long p2_result = part2(buttons);
  std::cout << "Part 2: " << p2_result << std::endl;
}

} // namespace day05
