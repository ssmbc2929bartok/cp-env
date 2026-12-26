#pragma once
// @snippet fast_bfs
// @desc 速いグリッドBFSと経路復元 (配列を使い回す。fixed_grid・wall_grid と使う)
#include "base.hpp"
#include "grid_dir.hpp"

// 何度も呼ぶ前提の BFS: 距離などの配列を使い回し、毎回の初期化をしない (訪問済みを世代番号で見分ける)。
// キューも固定長の配列。盤面の形は問わず、「v から方向 d に動いた先 (動けなければ -1)」を返す関数を渡す
//   FastBFS<G::SIZE> bfs;                       N はマス番号の上限 (FixedGrid・WallGrid の SIZE)
//   bfs.run(s, next);                           s から全体を探す
//   bfs.run(s, next, t);                        t に届いた時点でやめる (ほかのマスの距離は途中まで)
//   bfs.dist(v)                                 s からの最短の移動回数。届かない (調べていない) マスは -1
//   bfs.path(t)                                 s から t への最短経路の方向の文字列 ("URDL" の文字)。
//   bfs.path_dirs(t)                            同じく方向の番号の列。t == s なら空、届かないときも空
//                                               (届かないかどうかは dist(t) == -1 で調べる)
//   始点が複数のとき: bfs.begin(); bfs.add_source(s1); bfs.add_source(s2); bfs.search(next);
// next の例:
//   壁のマス '#' がある盤面 (FixedGrid<char, H, W> g):
//     bfs.run(s, [&](int v, int d) { int u = g.next(v, d); return u >= 0 && g[u] != '#' ? u : -1; });
//   辺に壁がある盤面 (WallGrid<H, W> g):
//     bfs.run(s, [&](int v, int d) { return g.next(v, d); });
template <int N>
struct FastBFS {
  array<int, N> dist_, prev_, que_;
  array<int8_t, N> dir_;
  array<uint32_t, N> seen_{};  // seen_[v] == gen_ なら、今回の探索で訪れた
  uint32_t gen_ = 0;
  int head_ = 0, tail_ = 0;

  void begin() {
    if (++gen_ == 0) {  // 一周したら (約 40 億回に1回) 本当に消す
      seen_.fill(0);
      gen_ = 1;
    }
    head_ = tail_ = 0;
  }
  void add_source(int s) {
    if (seen_[s] == gen_) {
      return;
    }
    seen_[s] = gen_;
    dist_[s] = 0;
    prev_[s] = -1;
    dir_[s] = -1;
    que_[tail_++] = s;
  }
  template <class F>
  void search(F&& next, int target = -1) {
    if (target >= 0 && seen_[target] == gen_) {
      return;
    }
    while (head_ < tail_) {
      int v = que_[head_++];
      for (int d = 0; d < 4; d++) {
        int u = next(v, d);
        if (u < 0 || seen_[u] == gen_) {
          continue;
        }
        seen_[u] = gen_;
        dist_[u] = dist_[v] + 1;
        prev_[u] = v;
        dir_[u] = d;
        que_[tail_++] = u;
        if (u == target) {
          return;
        }
      }
    }
  }
  template <class F>
  void run(int s, F&& next, int target = -1) {
    begin();
    add_source(s);
    search(next, target);
  }

  int dist(int v) const {
    return seen_[v] == gen_ ? dist_[v] : -1;
  }
  vector<int> path_dirs(int t) const {
    vector<int> res;
    if (dist(t) < 0) {
      return res;
    }
    for (int v = t; prev_[v] >= 0; v = prev_[v]) {
      res.push_back(dir_[v]);
    }
    reverse(res.begin(), res.end());
    return res;
  }
  string path(int t) const {
    string res;
    for (int d : path_dirs(t)) {
      res += DIR_CHAR[d];
    }
    return res;
  }
};
