#pragma once
#include <atomic>
#include <chrono>
#include "main.h"

struct chrono{
  std::atomic_bool stop {false};
  bool use_depth_limit = false;
  bool use_match_limit = false;
  bool use_move_limit = false;
  bool use_node_limit = false;
  i32 depth_limit = 0;
  time_point begin = 0;
  time_point match_time_limit = 0;
  time_point soft_time_limit = 0;
  time_point hard_time_limit = 0;
  time_point move_time_limit = 0;
  time_point time[n_colors] {};
  time_point inc[n_colors] {};
  [[nodiscard]] time_point adaptive_soft_limit(
    i32 scale) const;
  [[nodiscard]] time_point elapsed() const;
  [[nodiscard]] bool soft_limit_reached(
    i32 scale = 1000) const;
  [[nodiscard]] static i32 root_time_scale(
    i32 stable_depths,
    i32 score_drop,
    i32 average_drop,
    i32 effort_permille);
  static time_point now();
  u64 node_limit = 0;
  void reset();
  void init_time(
    bool side_to_move);
  void start();
  void update(
    u64 node_cnt);
};
