#pragma once
// @snippet timer
// @desc 経過時間の計測 (AHC の時間管理用。プログラム開始時点からも測れる)
#include "base.hpp"

// 経過時間の計測: 基準の時点からの秒数を返す
//   Timer timer;                    作った時点が基準
//   Timer timer(program_start);     プログラムの開始時点 (main より前) が基準。関数の中で作っても同じ
//   if (timer.elapsed() > 1.9) ...  1.9 秒を過ぎたら打ち切る、など
//   timer.reset();                  基準を今にする
// AHC の制限時間はプログラム全体にかかるので、全体の打ち切りには program_start を基準にした Timer を使う
// (AHC のテンプレートにも同じものが入っている。両方あっても二重定義にはならない)
#ifndef CPE_AHC_TIMER
#define CPE_AHC_TIMER
inline const chrono::steady_clock::time_point program_start = chrono::steady_clock::now();

struct Timer {
  chrono::steady_clock::time_point start = chrono::steady_clock::now();

  Timer() = default;
  explicit Timer(chrono::steady_clock::time_point s)
      : start(s) {}

  double elapsed() const {
    return chrono::duration<double>(chrono::steady_clock::now() - start).count();
  }

  void reset() {
    start = chrono::steady_clock::now();
  }
};
#endif
