#pragma once
// @snippet hill_climb
// @desc 山登り法の雛形 (最大化・最小化。State は annealing と同じ形)
#include "base.hpp"
#include "stat.hpp"
#include "timer.hpp"
#include "xorshift.hpp"

// 山登り法: 良くなる (か変わらない) 変更だけを受け入れる。State は annealing と同じ形
// (同じ State のまま anneal に変えて温度を足せば、焼きなましになる)。次の4つを用意する
//   double score;                      今のスコア
//   auto random_move(XorShift& rng);   近傍 (小さな変更) を1つ選んで返す。型は自由
//   double diff(const auto& mv);       その変更をしたときの、スコアの変化量 (新 - 旧)
//   void apply(const auto& mv);        その変更を実際に行う (score の更新は hill_climb がする)
//
//   State best = hill_climb(state, 1.8);                      最大化
//   State best = hill_climb(state, 1.8, {.minimize = true});  最小化
//   time_limit: 使う時間 [秒] (呼んだ時点から数える)
//   オプション (後ろの {} の中。書かなければ既定値):
//     .minimize = true        スコアを最小化する (既定は最大化)
//     .accept_equal = false   スコアが変わらない変更を受け入れない (既定は受け入れる。平らな所を動けるように)
//     .check_interval = 100   時刻を調べる間隔 [反復回数]。既定 128
//     .seed = 1               乱数の種 (既定は固定の種)
//     .name = "hc2"           統計の名前の頭 (既定 "climb")。終わると climb_iter、climb_accept、climb_best を出す
// 戻り値: 最後の状態 (悪くなる変更をしないので、これが最良)

struct ClimbOptions {
  bool minimize = false;
  bool accept_equal = true;
  int check_interval = 128;
  uint64_t seed = 0;  // 0 なら XorShift の既定の種
  const char* name = "climb";
};

template <class State>
State hill_climb(State state, double time_limit, ClimbOptions opt = {}) {
  Timer timer;
  XorShift rng = opt.seed ? XorShift(opt.seed) : XorShift();
  const double sign = opt.minimize ? -1.0 : 1.0;
  ll iter = 0, accepted = 0;
  for (int count = 0;; count--) {
    if (count == 0) {
      count = opt.check_interval;
      if (timer.elapsed() >= time_limit) {
        break;
      }
    }
    iter++;
    auto mv = state.random_move(rng);
    double d = sign * state.diff(mv);
    if (d > 0 || (d == 0 && opt.accept_equal)) {
      accepted++;
      state.apply(mv);
      state.score += sign * d;
    }
  }
  stat((string(opt.name) + "_iter").c_str(), iter);
  stat((string(opt.name) + "_accept").c_str(), accepted);
  stat((string(opt.name) + "_best").c_str(), state.score);
  return state;
}
