#pragma once
#include <mutex>
#include <string>
#include <thread>
#include "search.h"

constexpr auto engine_name = "Nullstar";
constexpr auto engine_version = "032";
constexpr auto engine_author = "Jasper Sinclair";

enum class option_type : uint8_t{
  spin, check
};

struct uci_option{
  std::string name;
  option_type type = option_type::spin;
  int min = 0;
  int max = 0;
  int spin_value = 0;
  bool check_value = false;

  static uci_option spin(
    const std::string& name,
    const int def,
    const int min,
    const int max){
    uci_option o;
    o.name = name;
    o.type = option_type::spin;
    o.spin_value = def;
    o.min = min;
    o.max = max;
    return o;
  }

  static uci_option check(
    const std::string& name,
    const bool def){
    uci_option o;
    o.name = name;
    o.type = option_type::check;
    o.check_value = def;
    return o;
  }
};

namespace uci{
  inline constexpr char start_fen[] =
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
  constexpr int default_contempt = 1;
  constexpr size_t default_hash = 256;
  constexpr thread_id default_threads = 1;
  extern bool verbose;
  extern board pos;
  extern int contempt;
  extern search search_info;
  extern std::jthread thread;
  extern std::mutex search_mutex;
  void apply_option(
    const std::string& name);
  u16 to_move(
    const std::string& str,
    board& b);
  void get_bestmove();
  void info();
  void init();
  void loop();
  void newgame();
  void go(
    std::istringstream& ss);
  void perft(
    std::istringstream& ss);
  void bench(
    std::istringstream& ss);
  void position(
    std::istringstream& ss);
  void setoption(
    std::istringstream& ss);
  void stop();
}
