#include <iostream>
#include "../src/chrono.h"

namespace {
  bool expect(
    const bool condition,
    const char* message){
    if (!condition)
      std::cerr << "Failure: " << message << "\n";
    return condition;
  }
}

int main(){
  bool passed = true;

  chrono tm;
  tm.soft_time_limit = 100;
  tm.hard_time_limit = 400;
  passed &= expect(tm.adaptive_soft_limit(600) == 60,
    "minimum root scale");
  passed &= expect(tm.adaptive_soft_limit(1000) == 100,
    "neutral root scale");
  passed &= expect(tm.adaptive_soft_limit(1600) == 160,
    "maximum root scale");
  passed &= expect(tm.adaptive_soft_limit(5000) == 200,
    "defensive scale clamp");

  const i32 neutral =
    chrono::root_time_scale(4,0,0,600);
  const i32 unstable =
    chrono::root_time_scale(0,0,0,600);
  const i32 stable =
    chrono::root_time_scale(8,0,0,600);
  const i32 falling =
    chrono::root_time_scale(4,40,25,600);
  const i32 rising =
    chrono::root_time_scale(4,-40,-25,600);
  const i32 diffuse =
    chrono::root_time_scale(4,0,0,250);
  const i32 concentrated =
    chrono::root_time_scale(4,0,0,900);

  passed &= expect(unstable > neutral,
    "an unstable best move should receive more time");
  passed &= expect(stable < neutral,
    "a stable best move should receive less time");
  passed &= expect(falling > neutral,
    "a falling score should receive more time");
  passed &= expect(rising < neutral,
    "a rising score should receive less time");
  passed &= expect(diffuse > neutral,
    "diffuse root effort should receive more time");
  passed &= expect(concentrated < neutral,
    "concentrated root effort should receive less time");
  passed &= expect(
    chrono::root_time_scale(0,1000,1000,0) == 1600,
    "upper root scale bound");
  passed &= expect(
    chrono::root_time_scale(100,-1000,-1000,1000) == 600,
    "lower root scale bound");

  if (!passed)
    return 1;

  std::cout << "Neutral scale: " << neutral << "\n";
  std::cout << "Unstable/stable: " << unstable << "/" << stable << "\n";
  std::cout << "Falling/rising: " << falling << "/" << rising << "\n";
  std::cout << "Diffuse/concentrated: "
    << diffuse << "/" << concentrated << "\n";
  std::cout << "Time-manager probe passed.\n";
  return 0;
}
