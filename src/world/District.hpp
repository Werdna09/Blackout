#pragma once
#include "core/Vec.hpp"
#include <array>
#include <vector>
inline constexpr float districtEdge = 41, bodyRadius = .32f;
enum class Form {
  Gable,
  Flat,
  Tree,
  Pine,
  Bench,
  Car,
  Bollard,
  Barrier,
  Monument
};
struct Block {
  Vec center, half, axis;
  float height; // Total height in metres, including the roof.
  Form form = Form::Gable;
  Vec side() const { return {-axis.y, axis.x}; }
  Vec world(Vec p) const { return center + axis * p.x + side() * p.y; }
  Vec local(Vec p) const {
    return {dot(p - center, axis), dot(p - center, side())};
  }
  std::array<Vec, 4> corners(float margin = 0) const;
};
// A walkable island between roads. Its convex boundary is rounded by the curb.
struct Parcel {
  std::vector<Vec> boundary;
  float sidewalk;
};
struct District {
  std::vector<Parcel> parcels;
  Vec plaza{-4.1f, 3.2f};
  float plazaRadius = 3.15f;
  std::vector<Block> blocks;
  District();
  bool free(Vec p, float radius = bodyRadius) const;
  // Earliest segment hit as a fraction of its length (1 for a clear path).
  float trace(Vec from, Vec to, float margin = 0) const;
  Vec move(Vec from, Vec delta) const;
};
