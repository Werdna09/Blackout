#include "ai/Navigation.hpp"
#include <algorithm>
#include <limits>
#include <queue>
Navigation::Navigation(const District &map) {
  for (auto &b : map.blocks)
    for (Vec p : b.corners(bodyRadius + .06f))
      if (map.free(p))
        nodes.push_back(p);
  edges.resize(nodes.size());
  for (int i = 0; i < (int)nodes.size(); ++i)
    for (int j = 0; j < i; ++j) {
      if (map.trace(nodes[i], nodes[j], bodyRadius) < 1)
        continue;
      float cost = length(nodes[i] - nodes[j]);
      edges[i].emplace_back(j, cost);
      edges[j].emplace_back(i, cost);
    }
}
std::vector<Vec> Navigation::path(const District &map, Vec from,
                                  Vec goal) const {
  if (!map.free(goal))
    return {};
  if (map.trace(from, goal, bodyRadius) >= 1)
    return {goal};
  int count = static_cast<int>(nodes.size());
  std::vector<float> dist(count, std::numeric_limits<float>::infinity());
  std::vector<int> parent(count, -1);
  using Entry = std::pair<float, int>;
  std::priority_queue<Entry, std::vector<Entry>, std::greater<>> open;
  for (int i = 0; i < count; ++i)
    if (map.trace(from, nodes[i], bodyRadius) >= 1) {
      dist[i] = length(nodes[i] - from);
      open.emplace(dist[i], i);
    }
  float best = std::numeric_limits<float>::infinity();
  int end = -1;
  while (!open.empty()) {
    auto [cost, i] = open.top();
    open.pop();
    if (cost != dist[i] || cost >= best)
      continue;
    float total = cost + length(nodes[i] - goal);
    if (total < best && map.trace(nodes[i], goal, bodyRadius) >= 1) {
      best = total;
      end = i;
    }
    for (auto [j, weight] : edges[i])
      if (cost + weight < dist[j]) {
        dist[j] = cost + weight;
        parent[j] = i;
        open.emplace(dist[j], j);
      }
  }
  if (end < 0)
    return {};
  std::vector<Vec> result{goal};
  for (int i = end; i >= 0; i = parent[i])
    result.push_back(nodes[i]);
  std::reverse(result.begin(), result.end());
  return result;
}
