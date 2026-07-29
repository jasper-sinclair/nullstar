#pragma once
#include <memory>
#include <thread>
#include "chrono.h"
#include "hash.h"
#include "movesort.h"

constexpr int min_display_time = 5000;
constexpr int max_threads = 256;
inline constexpr int continuation_ply = 6;
inline constexpr u64 time_check_interval = 1024;

enum search_type : u8{
  non_pv, node_pv, root
};

struct search_stack{
  i32 moved;
  int ply;
  int pv_size;
  int static_eval;
  u16 hash_move;
  u16 move;
  u16 pv[max_depth];
};

struct root_move_effort{
  u16 move;
  u64 nodes;
};

struct thread_data{
  explicit thread_data(
    const thread_id id) : root_depth(0), stack {},
    root_efforts {}, root_effort_count(0), id(id), node_count(0){}

  history histories;
  i32 root_depth;
  search_stack stack[max_ply + continuation_ply];
  std::vector<u16> pv;
  root_move_effort root_efforts[max_moves];
  int root_effort_count;
  thread_data() : root_depth(0), stack {},
    root_efforts {}, root_effort_count(0), id(0), node_count(0){}
  thread_id id;
  u64 node_count;
  u64 next_time_check = time_check_interval;
  void add_root_effort(
    u16 move,
    u64 nodes);
  void clear_root_effort();
  [[nodiscard]] i32 root_effort_permille(
    u16 move) const;
};

struct search{
  [[nodiscard]] std::string info(
    const thread_data& td,
    i32 depth,
    int score) const;
  bool selfplay_mode = false;
  int last_score = 0;

  [[nodiscard]] int get_last_score() const{
    return last_score;
  }

  [[nodiscard]] u64 node_count() const;
  chrono time;
  constexpr static i16 lmr_factor = 1000;
  hash_table hash;
  static i32 forward_pruning_table[max_depth][max_moves];
  static i32 log_reduction_table[max_depth][max_moves];
  static i32 move_count_pruning_table[max_depth];
  static void init();
  std::vector<std::thread> threads;
  std::vector<std::unique_ptr<thread_data>> thread_info;
  template <bool main_thread = true> u16 best_move(
    board& pos,
    thread_id id = 0);
  template <search_type st, bool skip_hash_move = false> int alpha_beta(
    board& pos,
    int alpha,
    int beta,
    i32 depth,
    thread_data& td,
    search_stack* ss);
  template <search_type st> int quiescence(
    board& pos,
    int alpha,
    int beta,
    thread_data& td,
    search_stack* ss);
  thread_id num_threads = 1;
  void clear();
  void set_hash_size(
    size_t mb);
  void set_num_threads(
    thread_id threadnum);
  void stop();
};

extern template u16 search::best_move<true>(
  board& pos,
  thread_id id);
extern template u16 search::best_move<false>(
  board& pos,
  thread_id id);
