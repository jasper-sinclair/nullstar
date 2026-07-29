#include "chrono.h"
#include <algorithm>
#include "main.h"
#include "uci.h"

void chrono::reset(){
  stop.store(false,std::memory_order_relaxed);
  use_depth_limit = false;
  use_match_limit = false;
  use_move_limit = false;
  use_node_limit = false;
  depth_limit = 0;
  begin = 0;
  match_time_limit = 0;
  soft_time_limit = 0;
  hard_time_limit = 0;
  move_time_limit = 0;
  time[white] = time[black] = 0;
  inc[white] = inc[black] = 0;
  node_limit = 0;
}

time_point chrono::now(){
  return std::chrono::duration_cast<milliseconds>(
      std::chrono::steady_clock::now().time_since_epoch())
    .count();
}

void chrono::start(){
  begin = now();
}

time_point chrono::elapsed() const{
  return now() - begin;
}

void chrono::init_time(
  const bool side_to_move){
  match_time_limit = time[side_to_move];
  if (match_time_limit){
    use_match_limit = true;
    constexpr time_point overhead = 30;
    const time_point available =
      std::max(SCTP(1),match_time_limit - overhead);
    const time_point safe_available =
      std::max(SCTP(1),3 * available / 4);
    const time_point increment = inc[side_to_move];

    // The soft limit is checked only after a completed iteration. The hard
    // limit is an emergency bound checked from inside the search. Keep an
    // additional fraction of the remaining clock in reserve so that thread
    // scheduling and GUI latency cannot turn a low-clock search into a loss
    // on time.
    soft_time_limit = std::clamp(
      match_time_limit / 20 + 3 * increment / 4,
      SCTP(1),
      safe_available);
    hard_time_limit = std::clamp(
      4 * soft_time_limit,
      soft_time_limit,
      safe_available);
  }
}

bool chrono::soft_limit_reached() const{
  return use_match_limit && elapsed() >= soft_time_limit;
}

void chrono::update(
  const u64 node_cnt){
  if ((use_match_limit && elapsed() >= hard_time_limit) ||
    (use_node_limit && node_cnt > node_limit) ||
    (use_move_limit && elapsed() >= move_time_limit)){
    stop.store(true,std::memory_order_relaxed);
  }
}
