#pragma once
// @snippet annealing
// @desc 焼きなまし法の雛形 (最大化・最小化。最良解の保存をコピー以外にもできる)
#include "base.hpp"
#include "stat.hpp"
#include "timer.hpp"
#include "xorshift.hpp"

// 焼きなまし法: 悪くなる変更も、温度に応じてときどき受け入れる山登り法。
// State は hill_climb と同じ形 (山登りで書いた State を、そのまま渡せる)。次の4つを用意する
//   double score;                      今のスコア
//   auto random_move(XorShift& rng);   近傍 (小さな変更) を1つ選んで返す。型は自由
//   double diff(const auto& mv);       その変更をしたときの、スコアの変化量 (新 - 旧)
//   void apply(const auto& mv);        その変更を実際に行う (score の更新は anneal がする)
// 最良の状態は、ふつうは State を丸ごとコピーして取っておく (最良から離れる直前にだけコピーする)。
// コピーが重い State では、次の2つも書くと、コピーの代わりにこれを使う
//   void save_best();                  今の状態を「最良」として、必要な部分だけ取っておく
//   void restore_best();               取っておいた状態に戻す (score は anneal が戻す)
//
//   State best = anneal(state, 1.8, 2.0, 0.01);                      最大化
//   State best = anneal(state, 1.8, 2.0, 0.01, {.minimize = true});  最小化
//   state:      最初の状態 (score も正しく入れておく)
//   time_limit: 使う時間 [秒] (呼んだ時点から数える。全体の残り時間は Timer(program_start) で測る)
//   temp_start, temp_end: 最初と最後の温度 (その間は指数的に下げる)。高いほど、悪くなる変更を受け入れやすい
//   オプション (後ろの {} の中。書かなければ既定値):
//     .minimize = true        スコアを最小化する (既定は最大化)
//     .check_interval = 100   時刻を調べる (温度を変える) 間隔 [反復回数]。既定 128。diff が重いなら小さく
//     .seed = 1               乱数の種 (既定は固定の種)
//     .name = "sa2"           統計の名前の頭 (既定 "anneal")。終わると stat で
//                             anneal_iter (反復回数)、anneal_accept (受理数)、anneal_best (最良スコア) を出す
// 戻り値: 見つかった中でスコアが最良の状態
// 受理判定は「d / temp > log(乱数)」と同じことを、exp を呼ばずに調べる (log は表を引いて近似する)

struct AnnealOptions {
  bool minimize = false;
  int check_interval = 128;
  uint64_t seed = 0;  // 0 なら XorShift の既定の種
  const char* name = "anneal";
};

// log(u) (u は (0, 1] の一様乱数) の近似。乱数の上位ビットの先頭の 0 の数で指数部を、続く 10 ビットで仮数部を決める
struct AnnealLog {
  array<double, 1024> table;  // table[i] = log(1 + (i + 0.5) / 1024)
  AnnealLog() {
    for (int i = 0; i < 1024; i++) {
      table[i] = log(1.0 + (i + 0.5) / 1024);
    }
  }
  double operator()(uint64_t r) const {  // r は 0 でないこと (xorshift は 0 を返さない)
    int lz = countl_zero(r);
    uint64_t m = r << lz;  // 最上位ビットが 1
    return table[(m >> 53) & 1023] - (lz + 1) * 0.6931471805599453;
  }
};

template <class State>
State anneal(State state, double time_limit, double temp_start, double temp_end, AnnealOptions opt = {}) {
  static const AnnealLog fast_log;
  constexpr bool custom_save = requires(State& s) { s.save_best(); s.restore_best(); };
  Timer timer;
  XorShift rng = opt.seed ? XorShift(opt.seed) : XorShift();
  const double sign = opt.minimize ? -1.0 : 1.0;  // 最小化はスコアの符号を反転して最大化として扱う
  optional<State> best;                           // コピーで保存するときの最良の状態
  double best_score = state.score;
  bool unsaved = true;  // 今の状態が最良で、まだ保存していない
  double temp = temp_start;
  ll iter = 0, accepted = 0;
  for (int count = 0;; count--) {
    if (count == 0) {  // 時刻を調べるのは遅いので、ときどきだけにする
      count = opt.check_interval;
      double t = timer.elapsed() / time_limit;  // 進み具合 (0 から 1)
      if (t >= 1.0) {
        break;
      }
      temp = temp_start * pow(temp_end / temp_start, t);  // 温度を少しずつ下げる
    }
    iter++;

    auto mv = state.random_move(rng);
    double d = state.diff(mv);
    // 良くなる変更は必ず、悪くなる変更は確率 exp(sign * d / temp) で受け入れる
    if (sign * d >= 0 || sign * d > temp * fast_log(rng.next())) {
      accepted++;
      double next_score = state.score + d;
      if (sign * (next_score - best_score) > 0) {
        best_score = next_score;
        unsaved = true;
      } else if (unsaved) {  // 最良の状態から離れる直前にだけ保存する
        if constexpr (custom_save) {
          state.save_best();
        } else {
          best = state;
        }
        unsaved = false;
      }
      state.apply(mv);
      state.score = next_score;
    }
  }
  stat((string(opt.name) + "_iter").c_str(), iter);
  stat((string(opt.name) + "_accept").c_str(), accepted);
  stat((string(opt.name) + "_best").c_str(), best_score);
  if (unsaved) {
    return state;
  }
  if constexpr (custom_save) {
    state.restore_best();
    state.score = best_score;
    return state;
  } else {
    return std::move(*best);
  }
}
