#pragma once
// @snippet xorshift
// @desc xorshift 乱数 (AHC 用の速い乱数。範囲・小数・シャッフル・ランダム選択)
#include "base.hpp"

// xorshift 乱数: mt19937 より速い乱数。焼きなまし法など、乱数を大量に使うとき用
//   XorShift rng;            種は固定 (何度実行しても同じ列になる)
//   XorShift rng(seed);      種を指定する (seed ごとに違う列になる)
//   rng.next_int(n)          0 以上 n 未満の整数 (n は 1 以上)
//   rng.next_int(l, r)       l 以上 r 未満の整数
//   rng.next_ll(n)           0 以上 n 未満の long long (next_ll(l, r) もある)
//   rng.next_double()        0 以上 1 未満の小数
//   rng.next_double(l, r)    l 以上 r 未満の小数
//   rng.next_bool(p)         確率 p で true (p を省略すると 0.5)
//   rng.shuffle(v)           v の中身をランダムに並べ替える
//   rng.choice(v)            v の要素をランダムに1つ選ぶ (参照を返す。v は空でないこと)
// 範囲つきの整数は、割り算の余り (%) ではなく掛け算で作る (速い。偏りは n / 2^64 以下)
// std::shuffle などに、標準の乱数の代わりに渡すこともできる
struct XorShift {
  using result_type = uint64_t;
  uint64_t x = 88172645463325252ULL;

  XorShift() = default;
  explicit XorShift(uint64_t seed) {
    // 似た種 (0, 1, 2, ...) でも互いに似ない列になるよう、種をかき混ぜてから使う (splitmix64)
    uint64_t z = seed + 0x9e3779b97f4a7c15ULL;
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    x = z ^ (z >> 31);
    if (x == 0) {  // 0 からは 0 しか出ないので避ける
      x = 88172645463325252ULL;
    }
  }

  uint64_t next() {
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    return x;
  }

  int next_int(int n) {
    return (int)(((unsigned __int128)next() * (uint64_t)n) >> 64);
  }

  int next_int(int l, int r) {
    return l + next_int(r - l);
  }

  ll next_ll(ll n) {
    return (ll)(((unsigned __int128)next() * (uint64_t)n) >> 64);
  }

  ll next_ll(ll l, ll r) {
    return l + next_ll(r - l);
  }

  double next_double() {
    return (next() >> 11) * (1.0 / (1ULL << 53));
  }

  double next_double(double l, double r) {
    return l + (r - l) * next_double();
  }

  bool next_bool(double p = 0.5) {
    return next_double() < p;
  }

  template <class V>
  void shuffle(V& v) {
    for (int i = (int)v.size() - 1; i > 0; i--) {
      swap(v[i], v[next_int(i + 1)]);
    }
  }

  template <class V>
  auto& choice(V& v) {
    return v[next_int((int)v.size())];
  }

  // 標準の乱数として使うための部分 (std::shuffle(v.begin(), v.end(), rng) など)
  static constexpr uint64_t min() {
    return 0;
  }
  static constexpr uint64_t max() {
    return UINT64_MAX;
  }
  uint64_t operator()() {
    return next();
  }
};
