#pragma once
#include "world/District.hpp"
#include <utility>
class Navigation {
  std::vector<Vec> nodes;
  std::vector<std::vector<std::pair<int, float>>> edges;

public:
  explicit Navigation(const District &district);
  std::vector<Vec> path(const District &district, Vec from, Vec goal) const;
};
