#pragma once
// @snippet wall_grid
// @desc 辺に壁がある盤面 (マスの間の壁の読み込みと、動けるかの判定)
#include "base.hpp"
#include "grid_dir.hpp"

// マスの間に壁がある盤面 (最大 H 行 W 列)。マス番号は i * W + j、方向は grid_dir の番号 (0=U 1=R 2=D 3=L)
//   WallGrid<40, 40> g;          H×W 全部を使う
//   WallGrid<40, 40> g(n, n);    実際の大きさが n×n (最大の大きさより小さくてよい)。外へは動けない
// 壁の入力は、AHC の過去問では次の形が多い ('1' が壁、'0' が壁なし。行ごとに空白なしの文字列):
//   v: 横に並ぶマスの間の壁。h 行 × (w - 1) 文字。v[i][j] は (i, j) と (i, j + 1) の間
//   h: 縦に並ぶマスの間の壁。(h - 1) 行 × w 文字。h[i][j] は (i, j) と (i + 1, j) の間
// どちらが先に来るか・文字は問題ごとに違うので、問題文を見て、その順に呼ぶ
//   g.read_h();  g.read_v();     標準入力から読む (istream を渡すこともできる)。壁の文字は既定で '1'
//   g.set_wall_v(i, j)           (i, j) と (i, j + 1) の間を壁にする
//   g.set_wall_h(i, j)           (i, j) と (i + 1, j) の間を壁にする
//   g.can_move(v, d)  g.can_move(i, j, d)   マス v (または (i, j)) から方向 d に動けるか
//   g.next(v, d)                 動けるなら動いた先のマス番号、動けないなら -1 (fast_bfs にそのまま使える)
//   g.id(i, j)  g.row(v)  g.col(v)          マス番号と行・列の変換
template <int H, int W>
struct WallGrid {
  static constexpr int SIZE = H * W;
  static constexpr int DELTA[4] = {-W, 1, W, -1};
  int h, w;
  array<uint8_t, SIZE> open{};  // open[v] の d ビット目が 1 なら、v から方向 d に動ける

  WallGrid(int h_ = H, int w_ = W)
      : h(h_), w(w_) {
    for (int i = 0; i < h; i++) {
      for (int j = 0; j < w; j++) {
        for (int d = 0; d < 4; d++) {
          int ni = i + DIR_DI[d], nj = j + DIR_DJ[d];
          if (0 <= ni && ni < h && 0 <= nj && nj < w) {
            open[id(i, j)] |= 1 << d;
          }
        }
      }
    }
  }

  static constexpr int id(int i, int j) {
    return i * W + j;
  }
  static constexpr int row(int v) {
    return v / W;
  }
  static constexpr int col(int v) {
    return v % W;
  }

  void set_wall_v(int i, int j) {
    open[id(i, j)] &= ~(1 << 1);
    open[id(i, j + 1)] &= ~(1 << 3);
  }
  void set_wall_h(int i, int j) {
    open[id(i, j)] &= ~(1 << 2);
    open[id(i + 1, j)] &= ~(1 << 0);
  }
  void read_v(istream& is = cin, char wall = '1') {
    for (int i = 0; i < h; i++) {
      string s;
      is >> s;
      for (int j = 0; j < w - 1; j++) {
        if (s[j] == wall) {
          set_wall_v(i, j);
        }
      }
    }
  }
  void read_h(istream& is = cin, char wall = '1') {
    for (int i = 0; i < h - 1; i++) {
      string s;
      is >> s;
      for (int j = 0; j < w; j++) {
        if (s[j] == wall) {
          set_wall_h(i, j);
        }
      }
    }
  }

  bool can_move(int v, int d) const {
    return open[v] >> d & 1;
  }
  bool can_move(int i, int j, int d) const {
    return can_move(id(i, j), d);
  }
  int next(int v, int d) const {
    return can_move(v, d) ? v + DELTA[d] : -1;
  }
};
