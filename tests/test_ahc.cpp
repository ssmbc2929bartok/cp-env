#include <bits/stdc++.h>
#include "ahc/annealing.hpp"
#include "ahc/beam_search.hpp"
#include "ahc/chokudai_search.hpp"
#include "ahc/fixed_vector.hpp"
#include "ahc/hill_climb.hpp"
#include "ahc/index_set.hpp"
#include "ahc/param.hpp"
#include "ahc/stat.hpp"
#include "ahc/timer.hpp"
#include "ahc/xorshift.hpp"
#include "ahc/zobrist.hpp"
#include "testutil.hpp"

// 標準エラーへの出力を横取りする (stat の確認用)
struct CaptureCerr {
  ostringstream oss;
  streambuf* old;
  CaptureCerr()
      : old(cerr.rdbuf(oss.rdbuf())) {}
  ~CaptureCerr() {
    cerr.rdbuf(old);
  }
};

// "[cpe] 名前=数値" の行を読んで、名前 → 値 にする。どの行もこの形でなければ失敗
map<string, double> parse_stats(const string& text) {
  static const regex line_re(R"(\[cpe\] ([A-Za-z0-9_]+)=(-?[0-9.e+\-]+|-?inf|nan))");
  map<string, double> res;
  istringstream is(text);
  string line;
  while (getline(is, line)) {
    smatch m;
    assert(regex_match(line, m, line_re));
    res[m[1]] = stod(m[2]);
  }
  return res;
}

// ------------------------------------------------------------ xorshift
void test_xorshift() {
  XorShift rng;
  // 既定の種は前の版と同じ (同じ列になる)
  {
    uint64_t x = 88172645463325252ULL;
    XorShift r;
    for (int i = 0; i < 100; i++) {
      x ^= x << 13;
      x ^= x >> 7;
      x ^= x << 17;
      assert(r.next() == x);
    }
  }
  // 同じ値がすぐには繰り返されない
  set<uint64_t> seen;
  for (int i = 0; i < 10000; i++) {
    seen.insert(rng.next());
  }
  assert(seen.size() == 10000);

  // next_int(n): 0 以上 n 未満で、偏りがない (各値の出現回数が期待値の ±10% 以内)
  for (int n : {1, 2, 3, 7, 10, 100}) {
    vector<int> cnt(n, 0);
    int trials = 20000 * n;
    for (int i = 0; i < trials; i++) {
      int x = rng.next_int(n);
      assert(0 <= x && x < n);
      cnt[x]++;
    }
    for (int c : cnt) {
      assert(abs(c - 20000) < 2000);
    }
  }
  // 大きな n でも範囲内で、上半分と下半分に半々に出る
  for (int n : {1000000007, INT_MAX}) {
    int upper = 0;
    for (int i = 0; i < 100000; i++) {
      int x = rng.next_int(n);
      assert(0 <= x && x < n);
      upper += x >= n / 2;
    }
    assert(abs(upper - 50000) < 1500);
  }
  // n が 2 のべき乗なら、上位ビットそのもの (掛け算で作っていることの確認)
  for (int k = 1; k <= 30; k++) {
    XorShift a(k), b(k);
    for (int i = 0; i < 100; i++) {
      assert(a.next_int(1 << k) == (int)(b.next() >> (64 - k)));
    }
  }
  // next_int(l, r): l 以上 r 未満で、両端の値が出る
  set<int> vals;
  for (int i = 0; i < 2000; i++) {
    int x = rng.next_int(-3, 4);
    assert(-3 <= x && x < 4);
    vals.insert(x);
  }
  assert(vals.size() == 7);
  // next_ll: int に収まらない範囲
  ll big = 4000000000000000000LL;
  int upper = 0;
  for (int i = 0; i < 100000; i++) {
    ll x = rng.next_ll(big);
    assert(0 <= x && x < big);
    upper += x >= big / 2;
    ll y = rng.next_ll(-big, big);
    assert(-big <= y && y < big);
  }
  assert(abs(upper - 50000) < 1500);

  // next_double(): 0 以上 1 未満で、平均がほぼ 0.5、10等分したどの区間にも偏りなく入る
  double sum = 0;
  vector<int> bucket(10, 0);
  int trials = 200000;
  for (int i = 0; i < trials; i++) {
    double x = rng.next_double();
    assert(0.0 <= x && x < 1.0);
    sum += x;
    bucket[(int)(x * 10)]++;
  }
  assert(abs(sum / trials - 0.5) < 0.01);
  for (int c : bucket) {
    assert(abs(c - trials / 10) < trials / 100);
  }
  // next_double(l, r)
  double lo = 1e9, hi = -1e9;
  for (int i = 0; i < 100000; i++) {
    double x = rng.next_double(-2.5, 3.5);
    assert(-2.5 <= x && x < 3.5);
    lo = min(lo, x);
    hi = max(hi, x);
  }
  assert(lo < -2.4 && hi > 3.4);

  // next_bool(p): 確率 p で true
  for (double p : {0.0, 0.1, 0.5, 0.9, 1.0}) {
    int t = 0;
    for (int i = 0; i < 100000; i++) {
      t += rng.next_bool(p);
    }
    assert(abs(t - p * 100000) < 1000);
  }

  // shuffle: 並べ替えになっていて、3要素の 6 通りが偏りなく出る
  map<vector<int>, int> perm;
  for (int i = 0; i < 60000; i++) {
    vector<int> v = {0, 1, 2};
    rng.shuffle(v);
    perm[v]++;
  }
  assert(perm.size() == 6);
  for (auto& [v, c] : perm) {
    assert(abs(c - 10000) < 600);
  }
  vector<int> big_v(1000);
  iota(big_v.begin(), big_v.end(), 0);
  rng.shuffle(big_v);
  vector<int> sorted_v = big_v;
  sort(sorted_v.begin(), sorted_v.end());
  for (int i = 0; i < 1000; i++) {
    assert(sorted_v[i] == i);
  }
  std::shuffle(big_v.begin(), big_v.end(), rng);  // 標準の乱数としても使える

  // choice: v の要素を偏りなく選び、参照を返す
  vector<int> v = {10, 20, 30, 40};
  map<int, int> chosen;
  for (int i = 0; i < 40000; i++) {
    chosen[rng.choice(v)]++;
  }
  assert(chosen.size() == 4);
  for (auto& [x, c] : chosen) {
    assert(count(v.begin(), v.end(), x) == 1);
    assert(abs(c - 10000) < 600);
  }
  rng.choice(v) = 0;
  assert(count(v.begin(), v.end(), 0) == 1);

  // 種: 同じ種なら同じ列、違う種 (0, 1, 2 のような近い種でも) なら違う列
  XorShift a, b;
  for (int i = 0; i < 100; i++) {
    assert(a.next() == b.next());
  }
  set<uint64_t> firsts;
  for (uint64_t s = 0; s < 1000; s++) {
    XorShift c(s), d(s);
    assert(c.next() == d.next());
    firsts.insert(c.next());
  }
  assert(firsts.size() == 1000);
}

// ------------------------------------------------------------ timer
void test_timer() {
  Timer timer;
  double prev = timer.elapsed();
  assert(0.0 <= prev && prev < 1.0);
  for (int i = 0; i < 1000; i++) {
    double now = timer.elapsed();
    assert(now >= prev);  // 戻らない
    prev = now;
  }
  this_thread::sleep_for(chrono::milliseconds(50));
  double after = timer.elapsed();
  assert(0.045 <= after && after < 5.0);

  // program_start 基準は、ここまでのテストの時間も含む
  Timer whole(program_start);
  assert(whole.elapsed() >= timer.elapsed());
  timer.reset();
  assert(timer.elapsed() < 0.04);
}

// ------------------------------------------------------------ param・stat
void test_param() {
  unsetenv("CPE_PARAM_alpha");
  assert(param("alpha", 1.5) == 1.5);
  assert(param_from_env("alpha", 1.5) == 1.5);
  setenv("CPE_PARAM_alpha", "2.25", 1);
  setenv("CPE_PARAM_width", "42", 1);
  setenv("CPE_PARAM_big", "-9000000000", 1);
  setenv("CPE_PARAM_tiny", "1e-3", 1);
  // 環境変数から読む部分は、LOCAL に関係なく読む
  assert(param_from_env("alpha", 1.5) == 2.25);
  assert(param_from_env("width", 7) == 42);
  assert(param_from_env("big", 0LL) == -9000000000LL);
  assert(param_from_env("tiny", 1.0) == 1e-3);
  assert(param_from_env("missing", 3) == 3);
  static_assert(is_same_v<decltype(param("width", 7)), int>);
  static_assert(is_same_v<decltype(param("alpha", 1.5)), double>);
#ifdef LOCAL
  // 手元: 環境変数があればその値
  assert(param("alpha", 1.5) == 2.25);
  assert(param("width", 7) == 42);
  assert(param("big", 0LL) == -9000000000LL);
#else
  // 提出時: 環境変数があっても既定値
  assert(param("alpha", 1.5) == 1.5);
  assert(param("width", 7) == 7);
  assert(param("big", 0LL) == 0);
#endif
  assert(param("missing", 3) == 3);
  unsetenv("CPE_PARAM_alpha");
  assert(param("alpha", 1.5) == 1.5);
}

void test_stat() {
  auto line = [](auto value) {
    ostringstream os;
    stat_write(os, "x_1", value);
    return os.str();
  };
  assert(line(123) == "[cpe] x_1=123\n");
  assert(line(-5LL) == "[cpe] x_1=-5\n");
  assert(line(9000000000000000000LL) == "[cpe] x_1=9000000000000000000\n");
  assert(line(0.1) == "[cpe] x_1=0.1\n");
  assert(line(1.5) == "[cpe] x_1=1.5\n");
  assert(line(-2.0) == "[cpe] x_1=-2\n");
  assert(line(true) == "[cpe] x_1=1\n");
  // 小数は読み戻すと同じ値
  for (double d : {1.0 / 3, 1e-300, 123456789.125, -7.75e20}) {
    string s = line(d);
    assert(stod(s.substr(10)) == d);
  }
  // stat は標準エラーに出す (手元でだけ)
  string out;
  {
    CaptureCerr cap;
    stat("iter", 42);
    stat("score", 2.5);
    out = cap.oss.str();
  }
#ifdef LOCAL
  assert(out == "[cpe] iter=42\n[cpe] score=2.5\n");
  auto st = parse_stats(out);
  assert(st["iter"] == 42 && st["score"] == 2.5);
#else
  assert(out.empty());
#endif
}

// ------------------------------------------------------------ 焼きなまし・山登り
// 焼きなましの確認用の問題: 0/1 の列を、隠した正解の列に近づける。スコア = 一致している個数
struct BitState {
  vector<int> x, target;
  double score = 0;

  int random_move(XorShift& rng) {
    return rng.next_int(x.size());  // 反転する位置
  }
  double diff(int i) const {
    return x[i] == target[i] ? -1 : 1;
  }
  void apply(int i) {
    x[i] ^= 1;
  }
};

// 近傍が (位置, 値) の組になる例: 数列の各要素を 0〜9 の正解の値に近づける。スコア = Σ|差| (最小化で使う)
struct ArrayState {
  vector<int> x, target;
  double score = 0;

  pair<int, int> random_move(XorShift& rng) {
    return {rng.next_int(x.size()), rng.next_int(0, 10)};
  }
  double diff(const pair<int, int>& mv) const {
    auto [i, v] = mv;
    return abs(v - target[i]) - abs(x[i] - target[i]);
  }
  void apply(const pair<int, int>& mv) {
    x[mv.first] = mv.second;
  }
};

ArrayState make_array_state(int n) {
  ArrayState a;
  a.x.assign(n, 0);
  a.target.resize(n);
  for (auto& t : a.target) {
    t = rnd(0, 9);
  }
  for (int i = 0; i < n; i++) {
    a.score += abs(a.x[i] - a.target[i]);
  }
  return a;
}

// 受理の確率の確認用: diff がいつも同じ値
struct ConstState {
  double d;
  double score = 0;
  int random_move(XorShift&) {
    return 0;
  }
  double diff(int) const {
    return d;
  }
  void apply(int) {}
};

// 最良の状態を正しく返すかの確認用: 温度が高いまま歩き回り、通ったスコアの最大・最小を記録する
int walk_copies = 0;
double walk_seen_max, walk_seen_min;
struct WalkState {
  vector<int> x;
  double score = 0;
  WalkState() = default;
  WalkState(const WalkState& o)
      : x(o.x), score(o.score) {
    walk_copies++;
  }
  WalkState(WalkState&&) = default;
  WalkState& operator=(const WalkState& o) {
    walk_copies++;
    x = o.x;
    score = o.score;
    return *this;
  }
  WalkState& operator=(WalkState&&) = default;

  int random_move(XorShift& rng) {
    return rng.next_int(x.size());
  }
  double diff(int i) const {
    return x[i] ? -1 : 1;
  }
  void apply(int i) {
    x[i] ^= 1;
    double s = count(x.begin(), x.end(), 1);
    walk_seen_max = max(walk_seen_max, s);
    walk_seen_min = min(walk_seen_min, s);
  }
};
// コピーの代わりに save_best・restore_best を使う版
struct WalkSaveState : WalkState {
  vector<int> saved;
  int saves = 0;
  void save_best() {
    saved = x;
    saves++;
  }
  void restore_best() {
    x = saved;
  }
};

template <class S>
void check_best_tracking(bool minimize) {
  int n = 60;
  S s;
  s.x.assign(n, minimize ? 1 : 0);
  s.score = minimize ? n : 0;
  walk_seen_max = walk_seen_min = s.score;
  walk_copies = 0;
  CaptureCerr cap;
  S best = anneal(std::move(s), 0.05, 4.0, 4.0, {.minimize = minimize});
  double real = count(best.x.begin(), best.x.end(), 1);
  assert(best.score == real);                                        // score が中身とずれていない
  assert(best.score == (minimize ? walk_seen_min : walk_seen_max));  // 通った中で最良
  // 温度が高いので、最後の状態は最良から離れている (= 保存した最良を返している)
  if constexpr (is_same_v<S, WalkSaveState>) {
    assert(walk_copies == 0);  // 丸ごとのコピーをしていない
    assert(best.saves > 0);
  } else {
    assert(walk_copies > 0);
  }
}

void test_annealing() {
  int n = 40;
  BitState s;
  s.x.assign(n, 0);
  s.target.resize(n);
  for (auto& t : s.target) {
    t = rnd(0, 1);
  }
  for (int i = 0; i < n; i++) {
    s.score += s.x[i] == s.target[i];
  }
  string err;
  {
    CaptureCerr cap;
    Timer timer;
    BitState best = anneal(s, 0.2, 2.0, 0.01);
    double used = timer.elapsed();
    assert(0.2 <= used && used < 2.0);  // 指定した時間だけ動いて止まる
    assert(best.x == best.target);      // 最適解に届く
    assert(best.score == n);            // score が実際の値とずれていない
    err = cap.oss.str();
  }
#ifdef LOCAL
  // 統計: anneal_iter・anneal_accept・anneal_best
  auto st = parse_stats(err);
  assert(st.size() == 3);
  assert(st["anneal_iter"] > 1000);
  assert(0 < st["anneal_accept"] && st["anneal_accept"] <= st["anneal_iter"]);
  assert(st["anneal_best"] == n);
#endif

  // 最小化: Σ|差| を 0 にする
  {
    CaptureCerr cap;
    ArrayState best = anneal(make_array_state(n), 0.2, 3.0, 0.01, {.minimize = true, .name = "sa_min"});
    assert(best.x == best.target);
    assert(best.score == 0);
#ifdef LOCAL
    auto st2 = parse_stats(cap.oss.str());
    assert(st2.count("sa_min_iter") && st2["sa_min_best"] == 0);
#endif
  }

  // 受理の確率: 温度 1 で diff が -1 (最小化なら +1) の変更は、確率 exp(-1) で受け入れる
  for (bool minimize : {false, true}) {
    CaptureCerr cap;
    ConstState c{minimize ? 1.0 : -1.0};
    anneal(c, 0.1, 1.0, 1.0, {.minimize = minimize, .seed = 5});
#ifdef LOCAL
    auto st3 = parse_stats(cap.oss.str());
    double rate = st3["anneal_accept"] / st3["anneal_iter"];
    assert(abs(rate - exp(-1.0)) < 0.01);
#endif
  }
  // 良くなる変更は必ず受け入れる
  {
    CaptureCerr cap;
    ConstState c{-1.0};
    [[maybe_unused]] ConstState res = anneal(c, 0.02, 1.0, 1.0, {.minimize = true});
#ifdef LOCAL
    auto st4 = parse_stats(cap.oss.str());
    assert(st4["anneal_accept"] == st4["anneal_iter"]);
    assert(res.score == -st4["anneal_iter"]);
#endif
  }

  // log の近似の精度
  {
    AnnealLog fl;
    XorShift rng(3);
    for (int i = 0; i < 100000; i++) {
      uint64_t r = rng.next() >> rng.next_int(64);
      if (r == 0) {
        continue;
      }
      double exact = log((double)r) - 64 * log(2.0);
      assert(abs(fl(r) - exact) < 1e-3);
    }
    assert(abs(fl(1) - (-64 * log(2.0))) < 1e-3);
  }

  // 最良の状態を返す (コピー版と save_best 版、最大化と最小化)
  for (bool minimize : {false, true}) {
    check_best_tracking<WalkState>(minimize);
    check_best_tracking<WalkSaveState>(minimize);
  }

  // 時刻を調べる間隔: diff が重い (1 ミリ秒) とき、間隔 1 ならほぼ時間どおりに止まる
  struct SlowState : ConstState {
    double diff(int) const {
      Timer t;
      while (t.elapsed() < 0.001) {
      }
      return 0;
    }
  };
  {
    CaptureCerr cap;
    SlowState slow{{0.0}};
    Timer timer;
    anneal(slow, 0.03, 1.0, 1.0, {.check_interval = 1});
    double used = timer.elapsed();
    assert(0.03 <= used && used < 0.06);
    timer.reset();
    anneal(slow, 0.03, 1.0, 1.0, {.check_interval = 64});
    assert(timer.elapsed() >= 0.064);  // 64 回分は止まらない
  }
}

// 山登りで書いた State を、そのまま焼きなましに渡せることの確認用。
// 位置 x (0〜99) を ±1 ずつ動かす。山が2つあり、x = 20 で 50 (局所解)、x = 80 で 100 (最適解)。
// 間の谷 (x = 37 あたりで 15) を越えないと最適解に届かないので、山登りは 20 で止まり、焼きなましは 80 に届く
double two_peaks(int x) {
  return max(50 - 2 * abs(x - 20), 100 - 2 * abs(x - 80));
}
struct PeakState {
  int x = 0;
  double score = two_peaks(0);
  bool minimize = false;  // true なら score = -two_peaks(x) にして最小化で使う
  int saved = 0;

  int random_move(XorShift& rng) {
    return rng.next_bool() ? 1 : -1;
  }
  double diff(int d) const {
    int nx = x + d;
    if (nx < 0 || nx >= 100) {
      return minimize ? 1e9 : -1e9;  // 外には出ない (決して受け入れられない変化量)
    }
    double v = two_peaks(nx) - two_peaks(x);
    return minimize ? -v : v;
  }
  void apply(int d) {
    x += d;
  }
  // 焼きなましがコピーの代わりに使う (山登りは使わないが、あっても同じ State で動く)
  void save_best() {
    saved = x;
  }
  void restore_best() {
    x = saved;
  }
};
// save_best・restore_best の無い、最小限の State
struct PlainPeakState : PeakState {
  void save_best() = delete;
};

template <class S>
void check_climb_then_anneal() {
  for (bool minimize : {false, true}) {
    CaptureCerr cap;
    S s;
    s.minimize = minimize;
    s.score = minimize ? -two_peaks(0) : two_peaks(0);
    double sign = minimize ? -1 : 1;
    // 山登り: 局所解の x = 20 で止まる
    S climbed = hill_climb(s, 0.05, {.minimize = minimize});
    assert(climbed.x == 20 && climbed.score == sign * 50);
    // 同じ State を、関数を変えて温度を足しただけで焼きなましに渡す: 谷を越えて x = 80 に届く
    S annealed = anneal(s, 0.2, 30.0, 0.1, {.minimize = minimize});
    assert(annealed.x == 80 && annealed.score == sign * 100);
    // 山登りの結果から焼きなましを続けても届く
    S chained = anneal(climbed, 0.2, 30.0, 0.1, {.minimize = minimize});
    assert(chained.x == 80 && chained.score == sign * 100);
  }
}

void test_climb_then_anneal() {
  check_climb_then_anneal<PeakState>();
  check_climb_then_anneal<PlainPeakState>();
}

void test_hill_climb() {
  int n = 40;
  BitState s;
  s.x.assign(n, 0);
  s.target.resize(n);
  for (auto& t : s.target) {
    t = rnd(0, 1);
  }
  for (int i = 0; i < n; i++) {
    s.score += s.x[i] == s.target[i];
  }
  string err;
  {
    CaptureCerr cap;
    Timer timer;
    BitState best = hill_climb(s, 0.1);
    assert(timer.elapsed() >= 0.1);
    assert(best.x == best.target && best.score == n);
    err = cap.oss.str();
  }
#ifdef LOCAL
  auto st = parse_stats(err);
  assert(st.size() == 3 && st["climb_best"] == n && st["climb_accept"] == n - s.score);
#endif
  {
    CaptureCerr cap;
    ArrayState best = hill_climb(make_array_state(n), 0.1, {.minimize = true});
    assert(best.x == best.target && best.score == 0);
  }
  // 変わらない変更: accept_equal で受け入れるかが決まる
  for (bool eq : {true, false}) {
    CaptureCerr cap;
    ConstState c{0.0};
    hill_climb(c, 0.02, {.accept_equal = eq, .name = "hc"});
#ifdef LOCAL
    auto st2 = parse_stats(cap.oss.str());
    assert(st2["hc_iter"] > 0);
    assert(st2["hc_accept"] == (eq ? st2["hc_iter"] : 0));
#endif
  }
  // 悪くなる変更は受け入れない
  {
    CaptureCerr cap;
    ConstState c{-1.0};
    ConstState res = hill_climb(c, 0.02);
    assert(res.score == 0);
    ConstState res2 = hill_climb(c, 0.02, {.minimize = true});  // 最小化なら -1 は良くなる変更
    assert(res2.score < 0);
  }
}

// ------------------------------------------------------------ ビームサーチ・chokudai サーチ
// 確認用の問題: 位置 0〜k-1 の直線上で、位置 0 から出発し、毎手 -1・0・+1 動く (外には出られない)。
// t 手目に位置 p に着くと val[t][p] を得る。合計の最大 (最小) を求める。答えは DP で分かる
struct LineProblem {
  int turns, k;
  vector<vector<int>> val;
};
const LineProblem* line_prob;

struct LineState {
  int turn = 0, pos = 0;
  double score = 0;
  vector<int> path;
  void expand(vector<LineState>& next) const {
    if (turn == line_prob->turns) {
      return;  // これ以上進めない
    }
    for (int d = -1; d <= 1; d++) {
      int np = pos + d;
      if (0 <= np && np < line_prob->k) {
        LineState s = *this;
        s.turn++;
        s.pos = np;
        s.score += line_prob->val[turn][np];
        s.path.push_back(np);
        next.push_back(s);
      }
    }
  }
};
struct LineHashState : LineState {
  uint64_t hash = 0;
  void expand(vector<LineHashState>& next) const {
    vector<LineState> tmp;
    LineState::expand(tmp);
    for (auto& s : tmp) {
      LineHashState h;
      static_cast<LineState&>(h) = s;
      h.hash = s.pos;  // 同じ手数で同じ位置なら、先は同じ
      next.push_back(h);
    }
  }
};

double line_dp(const LineProblem& p, bool minimize) {
  const double INF = 1e18;
  vector<double> dp(p.k, minimize ? INF : -INF);
  dp[0] = 0;
  for (int t = 0; t < p.turns; t++) {
    vector<double> nd(p.k, minimize ? INF : -INF);
    for (int q = 0; q < p.k; q++) {
      if (abs(dp[q]) >= INF) {
        continue;
      }
      for (int d = -1; d <= 1; d++) {
        int np = q + d;
        if (0 <= np && np < p.k) {
          double v = dp[q] + p.val[t][np];
          nd[np] = minimize ? min(nd[np], v) : max(nd[np], v);
        }
      }
    }
    dp = nd;
  }
  return minimize ? *min_element(dp.begin(), dp.end()) : *max_element(dp.begin(), dp.end());
}

// 手順が正しく、score が手順どおりの合計か
void check_line(const LineState& s, const LineProblem& p, int turns) {
  assert(s.turn == turns && (int)s.path.size() == turns);
  int pos = 0;
  double sum = 0;
  for (int t = 0; t < turns; t++) {
    assert(abs(s.path[t] - pos) <= 1 && 0 <= s.path[t] && s.path[t] < p.k);
    pos = s.path[t];
    sum += p.val[t][pos];
  }
  assert(s.pos == pos && s.score == sum);
}

void test_beam_search() {
  for (int iter = 0; iter < 30; iter++) {
    LineProblem p;
    p.turns = rnd(1, 6);
    p.k = rnd(1, 5);
    p.val.assign(p.turns, vector<int>(p.k));
    for (auto& row : p.val) {
      for (auto& v : row) {
        v = rnd(-20, 20);
      }
    }
    line_prob = &p;
    CaptureCerr cap;
    for (bool minimize : {false, true}) {
      double opt = line_dp(p, minimize);
      BeamOptions o{.minimize = minimize};
      // hash で重複を除けば、幅 k で DP と同じになる (各位置の最良だけが残る)
      LineHashState h = beam_search(LineHashState(), p.turns, p.k, o);
      check_line(h, p, p.turns);
      assert(h.score == opt);
      // 重複を除かなくても、幅が全通り (3^6) 以上なら最適
      LineState full = beam_search(LineState(), p.turns, 729, o);
      check_line(full, p, p.turns);
      assert(full.score == opt);
      // 幅 1 (貪欲) は最適以下で、手順は正しい
      LineState g = beam_search(LineState(), p.turns, 1, o);
      check_line(g, p, p.turns);
      assert(minimize ? g.score >= opt : g.score <= opt);
      // 手数を多めに指定しても、進めなくなった所の最良を返す
      LineState over = beam_search(LineState(), p.turns + 3, 729, o);
      check_line(over, p, p.turns);
      assert(over.score == opt);
      // chokudai サーチ: 全通りを展開し尽くせば最適 (時間を待たずに終わる)
      Timer timer;
      LineState c = chokudai_search(LineState(), p.turns, 1, 5.0, {.minimize = minimize});
      assert(timer.elapsed() < 2.0);
      check_line(c, p, p.turns);
      assert(c.score == opt);
      LineState c3 = chokudai_search(LineState(), p.turns, 3, 5.0, {.minimize = minimize});
      assert(c3.score == opt);
      // hash つき: 手順は正しく、最適以下。同じ (手数, 位置) は1回しか展開しない
      LineHashState ch = chokudai_search(LineHashState(), p.turns, 1, 5.0, {.minimize = minimize, .name = "ch"});
      check_line(ch, p, p.turns);
      assert(minimize ? ch.score >= opt : ch.score <= opt);
    }
#ifdef LOCAL
    auto st = parse_stats(cap.oss.str());
    assert(st["beam_turn"] == p.turns);
    assert(st["ch_expand"] <= p.turns * p.k);
    assert(st["chokudai_pass"] >= 1);
#endif
  }
  // 幅を絞ったとき、評価値の良い width 個を残している: 愚直なビーム (全候補を並べて上位を取る) と一致する
  // (同点があると残り方が変わるので、値の範囲を広くして同点を避ける)
  for (int iter = 0; iter < 30; iter++) {
    LineProblem p;
    p.turns = rnd(1, 8);
    p.k = rnd(2, 6);
    p.val.assign(p.turns, vector<int>(p.k));
    for (auto& row : p.val) {
      for (auto& v : row) {
        v = rnd(-1000000000, 1000000000);
      }
    }
    line_prob = &p;
    CaptureCerr cap;
    for (bool minimize : {false, true}) {
      for (int w : {1, 2, 3, 5}) {
        auto better = [&](const LineState& a, const LineState& b) {
          return minimize ? a.score < b.score : a.score > b.score;
        };
        vector<LineState> beam = {LineState()};
        for (int t = 0; t < p.turns; t++) {
          vector<LineState> next;
          for (auto& s : beam) {
            s.expand(next);
          }
          sort(next.begin(), next.end(), better);
          next.resize(min<int>(next.size(), w));
          beam = next;
        }
        LineState res = beam_search(LineState(), p.turns, w, {.minimize = minimize});
        check_line(res, p, p.turns);
        assert(res.score == beam[0].score);
      }
    }
  }

  // 時間切れ: 大きな問題で、時間どおりに止まって手順の正しい状態を返す
  LineProblem p;
  p.turns = 200;
  p.k = 30;
  p.val.assign(p.turns, vector<int>(p.k));
  for (auto& row : p.val) {
    for (auto& v : row) {
      v = rnd(0, 100);
    }
  }
  line_prob = &p;
  CaptureCerr cap;
  Timer timer;
  LineState c = chokudai_search(LineState(), p.turns, 2, 0.1);
  double used = timer.elapsed();
  assert(0.1 <= used && used < 0.5);
  check_line(c, p, c.turn);
  assert(c.turn > 0);
  LineHashState b = beam_search(LineHashState(), p.turns, 30, {});
  assert(b.score == line_dp(p, false));
}

// ------------------------------------------------------------ データ構造
void test_fixed_vector() {
  for (int iter = 0; iter < 200; iter++) {
    FixedVector<int, 20> fv;
    vector<int> ref;
    for (int op = 0; op < 200; op++) {
      int t = rnd(0, 5);
      if (t <= 1 && ref.size() < 20) {
        int x = rnd(-100, 100);
        fv.push_back(x);
        ref.push_back(x);
      } else if (t == 2 && !ref.empty()) {
        fv.pop_back();
        ref.pop_back();
      } else if (t == 3 && !ref.empty()) {
        int i = rnd(0, ref.size() - 1);
        fv.swap_remove(i);
        ref[i] = ref.back();
        ref.pop_back();
      } else if (t == 4 && !ref.empty()) {
        int i = rnd(0, ref.size() - 1);
        int x = rnd(-100, 100);
        fv[i] = x;
        ref[i] = x;
      } else if (t == 5 && rnd(0, 20) == 0) {
        fv.clear();
        ref.clear();
      }
      assert(fv.size() == (int)ref.size() && fv.empty() == ref.empty());
      assert(equal(fv.begin(), fv.end(), ref.begin(), ref.end()));
      if (!ref.empty()) {
        assert(fv.back() == ref.back());
      }
    }
    // コピーは独立している
    FixedVector<int, 20> cp = fv;
    assert(equal(cp.begin(), cp.end(), fv.begin(), fv.end()));
    if (!cp.empty()) {
      cp[0]++;
      assert(cp[0] != fv[0]);
    }
    FixedVector<int, 20> as;
    as.push_back(7);
    as = fv;
    assert(equal(as.begin(), as.end(), fv.begin(), fv.end()));
    const auto& cr = fv;
    int sum = 0, rsum = 0;
    for (int x : cr) {
      sum += x;
    }
    for (int x : ref) {
      rsum += x;
    }
    assert(sum == rsum);
  }
}

void test_index_set() {
  XorShift rng(7);
  for (int iter = 0; iter < 200; iter++) {
    int n = rnd(1, 30);
    IndexSet s(n);
    set<int> ref;
    for (int op = 0; op < 300; op++) {
      int t = rnd(0, 3);
      int x = rnd(0, n - 1);
      if (t <= 1) {
        assert(s.insert(x) == ref.insert(x).second);
      } else if (t == 2) {
        assert(s.erase(x) == (ref.erase(x) == 1));
      } else if (rnd(0, 30) == 0) {
        s.clear();
        ref.clear();
      }
      assert(s.size() == (int)ref.size() && s.empty() == ref.empty());
      for (int y = 0; y < n; y++) {
        assert(s.contains(y) == (ref.count(y) == 1));
      }
      vector<int> items(s.begin(), s.end());
      sort(items.begin(), items.end());
      assert(items == vector<int>(ref.begin(), ref.end()));
      for (int i = 0; i < s.size(); i++) {
        assert(ref.count(s[i]));
      }
    }
  }
  // random: 中身から偏りなく選ぶ
  IndexSet s(100);
  for (int x : {3, 14, 15, 92, 65}) {
    s.insert(x);
  }
  s.erase(15);
  map<int, int> cnt;
  for (int i = 0; i < 40000; i++) {
    cnt[s.random(rng)]++;
  }
  assert(cnt.size() == 4 && !cnt.count(15));
  for (auto& [x, c] : cnt) {
    assert(s.contains(x) && abs(c - 10000) < 600);
  }
}

void test_zobrist() {
  int n = 6, k = 3;
  Zobrist z(n, k);
  auto full_hash = [&](const vector<int>& b) {
    uint64_t h = 0;
    for (int i = 0; i < n; i++) {
      h ^= z(i, b[i]);
    }
    return h;
  };
  // 3^6 通りの盤面のハッシュがすべて異なる
  set<uint64_t> all;
  vector<int> b(n, 0);
  for (int m = 0; m < 729; m++) {
    int x = m;
    for (int i = 0; i < n; i++) {
      b[i] = x % k;
      x /= k;
    }
    all.insert(full_hash(b));
  }
  assert(all.size() == 729);
  // 1か所ずつ変えながら差分で更新したハッシュが、作り直したものと一致する
  b.assign(n, 0);
  uint64_t h = full_hash(b);
  for (int op = 0; op < 1000; op++) {
    int i = rnd(0, n - 1), v = rnd(0, k - 1);
    h ^= z(i, b[i]) ^ z(i, v);
    b[i] = v;
    assert(h == full_hash(b));
  }
  // k = 1 (ある/ない) と、種
  Zobrist z1(10);
  set<uint64_t> keys;
  for (int i = 0; i < 10; i++) {
    keys.insert(z1(i));
  }
  assert(keys.size() == 10);
  Zobrist za(10, 1, 5), zb(10, 1, 5), zc(10, 1, 6);
  assert(za(3) == zb(3) && za(3) != zc(3));
  Zobrist zd(10);
  assert(zd(4) == z1(4));  // 既定の種は固定
}

int main() {
  test_xorshift();
  test_timer();
  test_param();
  test_stat();
  test_annealing();
  test_hill_climb();
  test_climb_then_anneal();
  test_beam_search();
  test_fixed_vector();
  test_index_set();
  test_zobrist();
  cout << "OK" << endl;
}
