#pragma once
// @snippet zobrist
// @desc Zobrist ハッシュ (盤面などのハッシュを、1か所の変更につき XOR 1回で更新する)
#include "base.hpp"
#include "xorshift.hpp"

// Zobrist ハッシュ: 「位置 i が値 v」ごとに乱数を決めておき、盤面のハッシュをその XOR で表す。
// 1か所を変えたときは、古い値の乱数と新しい値の乱数を XOR するだけで更新できる
//   Zobrist z(n, k);          位置 0〜n-1、値 0〜k-1 (k を省略すると 1。「位置 i にある/ない」だけのとき)
//   uint64_t h = 0;
//   h ^= z(i, v);             位置 i に値 v を置いた (取り除くときも同じく XOR)
//   h ^= z(i, a) ^ z(i, b);   位置 i の値を a から b に変えた
//   h ^= z(i);                k = 1 のとき
//   Zobrist z(n, k, seed);    乱数の種を指定する (既定は固定の種)
struct Zobrist {
  int k;
  vector<uint64_t> table;

  Zobrist(int n, int values = 1, uint64_t seed = 0)
      : k(values), table((size_t)n * values) {
    XorShift rng = seed ? XorShift(seed) : XorShift(20261226);
    for (auto& x : table) {
      x = rng.next();
    }
  }

  uint64_t operator()(int i, int v = 0) const {
    return table[(size_t)i * k + v];
  }
};
