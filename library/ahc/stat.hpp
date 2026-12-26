#pragma once
// @snippet stat
// @desc AHC の統計 (反復回数など) を標準エラーに出す。手元でだけ出る
#include "base.hpp"

// 統計を1行出す: 標準エラーに "[cpe] 名前=数値" の行を出す。cpe ahc run がこの行を集めて記録する
//   stat("iter", iter);        → [cpe] iter=123456
//   stat("score", 1.5);        → [cpe] score=1.5
// LOCAL が定義されているとき (手元) だけ出す。提出時は何もしない。
// 名前は英数字と _ だけにする。小数は、読み戻すと同じ値になる最短の形で出す
// (AHC のテンプレートにも同じものが入っている。両方あっても二重定義にはならない)
#ifndef CPE_AHC_STAT
#define CPE_AHC_STAT
// 出力先を指定して1行書く部分 (ふつうは stat を使う)
template <class T>
void stat_write(ostream& os, const char* name, T value) {
  static_assert(is_arithmetic_v<T>, "stat の値は数値にする");
  char buf[64];
  to_chars_result r;
  if constexpr (is_same_v<T, bool>) {
    r = to_chars(buf, buf + 64, (int)value);
  } else {
    r = to_chars(buf, buf + 64, value);
  }
  os << "[cpe] " << name << '=' << string_view(buf, r.ptr - buf) << '\n';
}

template <class T>
void stat([[maybe_unused]] const char* name, [[maybe_unused]] T value) {
#ifdef LOCAL
  stat_write(cerr, name, value);
#endif
}
#endif
