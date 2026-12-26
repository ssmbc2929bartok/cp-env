#pragma once
// @snippet param
// @desc AHC のパラメータ (手元では環境変数 CPE_PARAM_名前 で上書き、提出時は既定値)
#include "base.hpp"

// パラメータを既定値つきで読む。型は既定値の型 (100.0 なら double、100 なら int、100LL なら ll)
//   const double temp_start = param("temp_start", 100.0);
//   const int width = param("width", 1000);
// LOCAL が定義されているとき (手元) だけ、環境変数 CPE_PARAM_temp_start などがあればその値を使う。
// 提出時 (LOCAL なし) は既定値をそのまま返し、環境変数も読まない。
// 名前は英数字と _ だけにする。値が数値として読めないときは、エラーを出して終了する
// (AHC のテンプレートにも同じものが入っている。両方あっても二重定義にはならない)
#ifndef CPE_AHC_PARAM
#define CPE_AHC_PARAM
// 環境変数から読む部分 (LOCAL かどうかに関係なく読む。ふつうは param を使う)
template <class T>
T param_from_env(const char* name, T def) {
  static_assert(is_arithmetic_v<T> && !is_same_v<T, bool>, "param の既定値は数値にする");
  string key = string("CPE_PARAM_") + name;
  const char* s = getenv(key.c_str());
  if (s == nullptr) {
    return def;
  }
  T value{};
  const char* end = s + strlen(s);
  auto [p, ec] = from_chars(s, end, value);
  if (ec != errc() || p != end || p == s) {
    fprintf(stderr, "%s=\"%s\" は、この型の数値として読めません\n", key.c_str(), s);
    exit(1);
  }
  return value;
}

template <class T>
T param([[maybe_unused]] const char* name, T def) {
#ifdef LOCAL
  return param_from_env(name, def);
#else
  return def;
#endif
}
#endif
