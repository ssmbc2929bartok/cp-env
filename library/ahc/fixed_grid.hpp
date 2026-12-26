#pragma once
// @snippet fixed_grid
// @desc 固定サイズの盤面 (std::array でコピーが速い。番兵 (外周) つきも選べる)
#include "base.hpp"
#include "grid_dir.hpp"

// 固定サイズの盤面: H 行 W 列の値を std::array で持つ。マスは1つの整数 (マス番号) で扱う
//   FixedGrid<char, 30, 30> g;            番兵なし。マス番号は i * W + j
//   FixedGrid<char, 30, 30, true> g;      番兵つき: 外周に1マスずつ余分なマスを持ち、範囲外の判定を省ける
//   g.id(i, j)    (i, j) のマス番号       g.row(v), g.col(v)   マス番号 v の行・列
//   g[v]  g(i, j)                         値 (参照)
//   g.next(v, d)  v から方向 d (grid_dir の番号) に1歩動いたマス番号。番兵なしでは、盤面の外なら -1
//                 番兵つきでは常に v + DELTA[d] (外周のマスに入る。外周には壁などの値を入れておく)
//   g.fill(x)  g.fill_border(x)           全部を x に / 外周 (番兵) だけを x に (番兵つきのみ)
//   FixedGrid::SIZE                       マス番号の上限 (配列の大きさ。fast_bfs の大きさに使う)
// 実際の盤面が H×W より小さい問題では、番兵つきを最大の大きさで作り、使わないマスにも壁の値を入れる
template <class T, int H, int W, bool SENTINEL = false>
struct FixedGrid {
  static constexpr int PAD = SENTINEL ? 1 : 0;
  static constexpr int SW = W + 2 * PAD;  // 1行の幅 (番兵を含む)
  static constexpr int SIZE = (H + 2 * PAD) * SW;
  static constexpr int DELTA[4] = {-SW, 1, SW, -1};
  array<T, SIZE> a{};

  static constexpr int id(int i, int j) {
    return (i + PAD) * SW + (j + PAD);
  }
  static constexpr int row(int v) {
    return v / SW - PAD;
  }
  static constexpr int col(int v) {
    return v % SW - PAD;
  }
  static constexpr bool inside(int i, int j) {
    return 0 <= i && i < H && 0 <= j && j < W;
  }
  static constexpr int next(int v, int d) {
    if constexpr (SENTINEL) {
      return v + DELTA[d];
    } else {
      int i = v / W + DIR_DI[d], j = v % W + DIR_DJ[d];
      return inside(i, j) ? i * W + j : -1;
    }
  }

  T& operator[](int v) {
    return a[v];
  }
  const T& operator[](int v) const {
    return a[v];
  }
  T& operator()(int i, int j) {
    return a[id(i, j)];
  }
  const T& operator()(int i, int j) const {
    return a[id(i, j)];
  }
  void fill(const T& x) {
    a.fill(x);
  }
  void fill_border(const T& x) {
    static_assert(SENTINEL, "fill_border は番兵つきの盤面だけ");
    for (int j = -1; j <= W; j++) {
      a[id(-1, j)] = a[id(H, j)] = x;
    }
    for (int i = 0; i < H; i++) {
      a[id(i, -1)] = a[id(i, W)] = x;
    }
  }
};
