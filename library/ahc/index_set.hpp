#pragma once
// @snippet index_set
// @desc 0〜n-1 の整数の集合 (追加・削除・所属判定・ランダムに1つ選ぶ が O(1))
#include "base.hpp"

// 0 以上 n 未満の整数の集合。追加・削除・所属判定・ランダム選択がすべて O(1)
//   IndexSet s(n);
//   s.insert(x)      x を足す (足したら true、もうあったら false)
//   s.erase(x)       x を消す (消したら true、無かったら false)
//   s.contains(x)    x があるか
//   s.random(rng)    ランダムに1つ選ぶ (rng は XorShift など next_int を持つもの。空でないこと)
//   s.size()  s.empty()  s.clear()  s[i] (i 番目。順番は追加・削除で変わる)  for (int x : s)
// 中身を走査している間に insert・erase をすると、順番が変わるので注意
struct IndexSet {
  vector<int> items, pos;  // pos[x] = items の中での x の位置 (無ければ -1)

  IndexSet(int n = 0)
      : pos(n, -1) {}

  bool insert(int x) {
    if (pos[x] != -1) {
      return false;
    }
    pos[x] = items.size();
    items.push_back(x);
    return true;
  }
  bool erase(int x) {
    if (pos[x] == -1) {
      return false;
    }
    int last = items.back();
    items[pos[x]] = last;
    pos[last] = pos[x];
    items.pop_back();
    pos[x] = -1;
    return true;
  }
  bool contains(int x) const {
    return pos[x] != -1;
  }
  template <class RNG>
  int random(RNG& rng) const {
    return items[rng.next_int((int)items.size())];
  }
  void clear() {
    for (int x : items) {
      pos[x] = -1;
    }
    items.clear();
  }
  int size() const {
    return items.size();
  }
  bool empty() const {
    return items.empty();
  }
  int operator[](int i) const {
    return items[i];
  }
  auto begin() const {
    return items.begin();
  }
  auto end() const {
    return items.end();
  }
};
