// @snippet AHC
// @desc AHC用テンプレート (開始時刻からのタイマー・入力・パラメータ・統計つき)
#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i, a, b) for (ll i = a; i < b; ++i)
#define rrep(i, a, b) for (ll i = a; i >= b; --i)
#ifndef LOCAL
#define cerr \
  if (false) cerr
#endif

// --- 初期設定（入出力の高速化と小数15桁出力） ---
// 対話型の問題では、出力のたびに flush する (endl か cout.flush())。しないと相手に届かない
struct Init {
  Init() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);
  }
} init;
// ------------------------------------------------

// --- ライブラリの timer・param・stat と同じもの (それらのスニペットを貼っても二重定義にはならない) ---
#ifndef CPE_AHC_TIMER
#define CPE_AHC_TIMER
inline const chrono::steady_clock::time_point program_start = chrono::steady_clock::now();

struct Timer {
  chrono::steady_clock::time_point start = chrono::steady_clock::now();

  Timer() = default;
  explicit Timer(chrono::steady_clock::time_point s)
      : start(s) {}

  double elapsed() const {
    return chrono::duration<double>(chrono::steady_clock::now() - start).count();
  }

  void reset() {
    start = chrono::steady_clock::now();
  }
};
#endif
#ifndef CPE_AHC_PARAM
#define CPE_AHC_PARAM
// 手元 (LOCAL) では環境変数 CPE_PARAM_名前 があればその値、提出時は既定値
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
#ifndef CPE_AHC_STAT
#define CPE_AHC_STAT
// 手元 (LOCAL) でだけ、標準エラーに "[cpe] 名前=数値" を出す (cpe ahc run が集める)
template <class T>
void stat_write(ostream& os, const char* name, T value) {
  static_assert(is_arithmetic_v<T>, "stat の値は数値にする");
  char buf[64];
  to_chars_result r;
  if constexpr (is_same_v<T, bool>) {
    r = to_chars(buf, buf + 64, (int)value);
  } else {
    r = to_chars(buf, buf + 64, value);
  }
  os << "[cpe] " << name << '=' << string_view(buf, r.ptr - buf) << '\n';
}

template <class T>
void stat([[maybe_unused]] const char* name, [[maybe_unused]] T value) {
#ifdef LOCAL
  stat_write(cerr, name, value);
#endif
}
#endif
// ------------------------------------------------

Timer timer(program_start);                          // プログラム開始からの経過時間
const double TIME_LIMIT = param("time_limit", 1.9);  // 手元では CPE_PARAM_time_limit で変えられる

// 使うライブラリ (xorshift、annealing など) は、ここに貼る

// 入力 (問題に合わせて書き換える)
struct Input {
  int n;

  void read() {
    cin >> n;
  }
};

// 解 (問題に合わせて書き換える)
struct Solution {
  vector<int> ans;

  void print() const {
    for (int x : ans) {
      cout << x << '\n';
    }
  }
};

Solution solve(const Input& in) {
  Solution sol;
  sol.ans.assign(in.n, 0);
  ll iter = 0;
  while (timer.elapsed() < TIME_LIMIT) {
    iter++;
    // @cursor
    break;  // 時間いっぱい改善するなら、この行を消す
  }
  stat("iter", iter);
  return sol;
}

int main() {
  Input in;
  in.read();
  Solution sol = solve(in);
  sol.print();
  stat("time_ms", (ll)(timer.elapsed() * 1000));
  return 0;
}

// Pre-written library: https://github.com/ssmbc2929bartok/cp-env
