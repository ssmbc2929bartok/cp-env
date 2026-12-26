#pragma once
// @snippet fixed_vector
// @desc 最大サイズ固定の vector (メモリ確保なし。コピーは使っている分だけ)
#include "base.hpp"

// 最大サイズ固定の vector: 中身を配列で持つので、メモリ確保が起きない。ビームサーチの状態などに向く
//   FixedVector<int, 100> v;        最大 100 個
//   v.push_back(x); v.pop_back();   末尾に足す・末尾を消す
//   v[i]  v.back()  v.size()  v.empty()  v.clear()  for (int x : v)
//   v.swap_remove(i);               i 番目を消す (末尾の要素を i 番目に移す。O(1)。順番は変わる)
// 最大サイズを超えて足したときの確認は、デバッグ用フラグ (_GLIBCXX_DEBUG) のときだけ行う
template <class T, int N>
struct FixedVector {
  T data[N];
  int sz = 0;

  FixedVector() = default;
  FixedVector(const FixedVector& o)
      : sz(o.sz) {
    copy(o.data, o.data + o.sz, data);
  }
  FixedVector& operator=(const FixedVector& o) {
    sz = o.sz;
    copy(o.data, o.data + o.sz, data);
    return *this;
  }

  void push_back(const T& x) {
    check(sz < N);
    data[sz++] = x;
  }
  void pop_back() {
    check(sz > 0);
    sz--;
  }
  void swap_remove(int i) {
    check(0 <= i && i < sz);
    data[i] = data[--sz];
  }
  void clear() {
    sz = 0;
  }

  T& operator[](int i) {
    check(0 <= i && i < sz);
    return data[i];
  }
  const T& operator[](int i) const {
    check(0 <= i && i < sz);
    return data[i];
  }
  T& back() {
    check(sz > 0);
    return data[sz - 1];
  }
  const T& back() const {
    check(sz > 0);
    return data[sz - 1];
  }
  int size() const {
    return sz;
  }
  bool empty() const {
    return sz == 0;
  }
  T* begin() {
    return data;
  }
  T* end() {
    return data + sz;
  }
  const T* begin() const {
    return data;
  }
  const T* end() const {
    return data + sz;
  }

  static void check([[maybe_unused]] bool ok) {
#ifdef _GLIBCXX_DEBUG
    assert(ok);
#endif
  }
};
