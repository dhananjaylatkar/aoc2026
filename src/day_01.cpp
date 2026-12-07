#include <cstdint>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>

using namespace std;

int main() {
  uint64_t p1 = 1;
  uint64_t p2 = 1;
  uint64_t id;
  unordered_map<uint64_t, uint64_t> count;

  auto cmp_top = [](pair<uint64_t, uint64_t> i1, pair<uint64_t, uint64_t> i2) {
    return i1.second > i2.second;
  };
  priority_queue<pair<uint64_t, uint64_t>, vector<pair<uint64_t, uint64_t>>,
                 decltype(cmp_top)>
      top3(cmp_top);

  auto cmp_bot = [](pair<uint64_t, uint64_t> i1, pair<uint64_t, uint64_t> i2) {
    return i1.second < i2.second;
  };
  priority_queue<pair<uint64_t, uint64_t>, vector<pair<uint64_t, uint64_t>>,
                 decltype(cmp_bot)>
      bot3(cmp_bot);

  while (cin >> id) {
    count[id]++;
  }

  for (const auto &cur : count) {
    if (top3.size() < 3) {
      top3.push(cur);
    } else if (cur.second > top3.top().second) {
      top3.pop();
      top3.push(cur);
    }

    if (bot3.size() < 3) {
      bot3.push(cur);
    } else if (cur.second < bot3.top().second) {
      bot3.pop();
      bot3.push(cur);
    }
  }

  for (; !top3.empty(); top3.pop()) {
    // cout << top3.top().first << " -> " << top3.top().second << endl;
    p1 *= top3.top().first;
  }
  for (; !bot3.empty(); bot3.pop()) {
    // cout << bot3.top().first << " -> " << bot3.top().second << endl;
    p2 *= bot3.top().first;
  }

  cout << "p1: " << p1 << endl;
  cout << "p2: " << p2 << endl;

  return 0;
}
