// @snippet AtCoder
// @desc 競技プログラミング用のC++テンプレート

// clang-format off
#include <bits/stdc++.h>
// std::vector<bool> が std::basic_string<bool> を 継承
// (ACL が vector<bool> を使うので、<atcoder/all> より前に置く。後ろに置くとコンパイルエラーになる)
template<>
struct std::vector<bool>: std::basic_string<bool> {
    using std::basic_string<bool>::basic_string, std::basic_string<bool>::operator =;
    explicit vector(size_t n): vector(n, false) {}
};
#include <atcoder/all>
using namespace std;
using ll = long long;
using namespace atcoder;
using mint = modint998244353;
#define pb push_back
#define Yes(b) ((b) ? "Yes" : "No") // Yes/No
#define all(a) (a).begin(), (a).end() // イテレータ一気書き
#define rall(a) (a).rbegin(), (a).rend() // 逆イテレータ一気書き
#define rep(i, a, b) for (ll i = a; i < b; ++i)
#define rrep(i, a, b) for (ll i = a; i >= b; --i)
#define $(idx) (std::get<(idx)>(std::forward_as_tuple(_args...))) // 引数を取得する
#define lambda(...) ([&](auto&&... _args) { return (__VA_ARGS__); }) // ラムダ式を短縮化する
template <typename T> inline T gcd(T a, T b) { return (b == 0) ? a : gcd(b, a % b);} // 最大公約数
template <typename T> inline T lcm(T a, T b) { return (a * b) / gcd(a, b);} // 最小公倍数
template <typename T> inline T ceil(T a,T b) {return (a+(b-1))/b;} // 天井関数
template <typename T> inline T floor(T a,T b) {return a/b;} // 床関数
// 多次元vectorを簡潔にする
template<class T, size_t n, size_t idx = 0>
auto make_vec(const size_t (&d)[n], const T& init) noexcept {
    if constexpr (idx < n) return std::vector(d[idx], make_vec<T, n, idx + 1>(d, init));
    else return init;
}
template<class T, size_t n>
auto make_vec(const size_t (&d)[n]) noexcept {
    return make_vec(d, T{});
}
#ifndef LOCAL
#define cerr \
  if (false) cerr
#endif
// --- 初期設定（入出力の高速化と小数15桁出力） ---
struct Init {
  Init() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);
  }
} init;
// ------------------------------------------------
// clang-format on

int main() {
  // @cursor
  return 0;
}

// Pre-written library: https://github.com/ssmbc2929bartok/cp-env/tree/main/library
