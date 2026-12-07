#include <cstdint>
#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

unordered_map<char, uint8_t> location{
    {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5},
};

uint8_t get_dist(char start, char end) {
  if (start == end)
    return 6;

  uint8_t location_start = location[start];
  uint8_t location_end = location[end];

  if (location_start < location_end)
    return location_end - location_start;

  return location_end - location_start + 6;
}

uint64_t get_dist2(char start, char end, uint64_t freq) {
  if (freq == 0)
    return 0;

  return get_dist(start, end) + 6 * (freq - 1);
}

int main() {
  uint64_t p1 = 0;
  uint64_t p2 = 0;
  string program;
  char cur = 'r';
  unordered_map<char, uint64_t> freq;

  cin >> program;

  for (char next : program) {
    p1 += get_dist(cur, next);
    cur = next;
    freq[next]++;
  }

  program = "rvbgyo";
  cur = 'r';
  for (char next : program) {
    uint64_t dist = get_dist2(cur, next, freq[next]);
    if (dist) {
      p2 += dist;
      cur = next;
    }
  }

  cout << "p1: " << p1 << endl;
  cout << "p2: " << p2 << endl;
}
