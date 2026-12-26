#pragma once
// @snippet grid_dir
// @desc グリッドの4方向 (UDLR の文字との変換・逆向き・回転)
#include "base.hpp"

// グリッドの4方向。番号は時計回りに 0=U, 1=R, 2=D, 3=L
//   U (上): 行 i が 1 減る    R (右): 列 j が 1 増える
//   D (下): 行 i が 1 増える  L (左): 列 j が 1 減る
// (i 行 j 列のマスを (i, j) と書き、(0, 0) が左上。dxdy4 とは番号の並びが違うので混ぜない)
//   DIR_DI[d], DIR_DJ[d]    方向 d に1歩動いたときの行・列の増分
//   DIR_CHAR[d]             方向 d の文字 ('U', 'R', 'D', 'L')
//   dir_index(c)            文字 c ('U' 'R' 'D' 'L') の方向の番号。それ以外の文字は -1
//   dir_rev(d)              逆向き (U ↔ D, L ↔ R)
//   dir_right(d)            右に 90 度回す (U → R → D → L → U)
//   dir_left(d)             左に 90 度回す (U → L → D → R → U)
constexpr int DIR_DI[4] = {-1, 0, 1, 0};
constexpr int DIR_DJ[4] = {0, 1, 0, -1};
constexpr char DIR_CHAR[5] = "URDL";

constexpr int dir_index(char c) {
  switch (c) {
    case 'U':
      return 0;
    case 'R':
      return 1;
    case 'D':
      return 2;
    case 'L':
      return 3;
    default:
      return -1;
  }
}
constexpr int dir_rev(int d) {
  return d ^ 2;
}
constexpr int dir_right(int d) {
  return (d + 1) & 3;
}
constexpr int dir_left(int d) {
  return (d + 3) & 3;
}
