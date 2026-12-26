# ライブラリの使い方

競技プログラミング用の自作ライブラリです。1ファイルに1機能で、`library/<分野>/<名前>.hpp` に置いています。
UnionFind・セグメント木・遅延セグメント木・SCC・フロー・modint は AtCoder Library(ACL)を使うので、ここにはありません。

## 使い方は2通り

### 1. スニペットで貼る(ふだんはこちら)

`.cpp` を開いて名前(下の表の「名前」)を打ち、候補から選ぶと、中身がその場に貼り付けられます。貼ったコードはそのまま提出できます。

- 候補の説明に `[先に貼る: graph]` と出るものは、その名前のスニペットを先に(上に)貼ってください。
- 貼る場所は、`using ll = long long;` より下、`main` より上です。
- スニペットは `cpe vscode` で各作業フォルダに配ります。ライブラリを直したあとは、もう一度 `cpe vscode` を実行してください。
- 配ったのに候補に出ないときは、VS Code のウィンドウを再読み込みします(F1 →「ウィンドウの再読み込み」)。VS Code は、あとから増えたスニペットのファイルに気づかないことがあります。

### 2. `#include` で読み込む

```cpp
#include <bits/stdc++.h>
#include "graph/dijkstra.hpp"
using namespace std;
```

- `cpe test` や `cpe run` は、このまま動きます。
- 提出先には自作ライブラリが無いので、提出の前に `cpe bundle` で1ファイルに展開し、`submit/` にできたファイルを提出します(AtCoder でも必要です)。
- `#include <bits/stdc++.h>` は、必ず最初の `#include` にしてください(コンパイルを速くする仕組みが、最初の1つにしか効かないため)。

## 共通の決まり

- 頂点番号・添字は **0 始まり**です。1 始まりの入力は、読み込むときに 1 を引きます(`read_graph` は既定で 1 を引きます)。
- 区間は **半開区間 `[l, r)`** です(`l` を含み、`r` を含まない)。
- 最短距離で「届かない」ときは **-1** を返します。
- `ll` は `long long` です。テンプレートの先頭(`#include <bits/stdc++.h>`、`using namespace std;`、`using ll = long long;`)がある前提で書いています。

## 一覧

### 小物(`util/`)

| 名前 | 内容 | 使い方 |
|---|---|---|
| `dxdy4` | 4方向(上下左右)の移動量 | `for (int d = 0; d < 4; d++) { int ni = i + dx[d], nj = j + dy[d]; }` |
| `dxdy8` | 8方向の移動量 | `dxdy4` と同じ形で、`d < 8` |
| `chminmax` | 小さい方・大きい方に更新する。更新したら `true` | `chmin(ans, x);` `if (chmax(best, x)) { ... }` |
| `compress` | 座標圧縮 | `Compress c(a);` `c.get(x)`(x が小さい方から何番目か) `c[i]`(元の値) `c.size()` |
| `rle` | ランレングス圧縮 | `for (auto [ch, cnt] : rle(s)) { ... }` |
| `print128` | `__int128` の出力 | `lll x = ...;` `print128(x);` 文字列が欲しいときは `str128(x)` |
| `debug` | デバッグ出力(手元でだけ動く) | `debug(x, v, mp);` → `[L12] x, v, mp = 5, [1, 2], [(1, 2)]` |
| `ordered_set` | k 番目の要素を取れる set | `ordered_set<int> s;` `*s.find_by_order(k)` `s.order_of_key(x)` |

### グリッド(`grid/`)

| 名前 | 内容 | 使い方 |
|---|---|---|
| `inside` | マスがグリッドの中にあるか | `if (!inside(ni, nj, h, w)) { continue; }` |
| `grid_bfs` | グリッドの最短移動回数(始点は複数可) | `auto dist = grid_bfs(grid, {{si, sj}});` 壁の文字を変えるときは第3引数 |

### グラフ(`graph/`)

`graph` 以外は、先に `graph` が必要です。

| 名前 | 内容 | 使い方 |
|---|---|---|
| `graph` | グラフ型と辺の読み込み | `Graph g = read_graph(n, m);` `WGraph g = read_wgraph(n, m);` |
| `bfs` | 最短距離(辺の本数) | `vector<int> dist = bfs(g, s);` |
| `dijkstra` | 最短距離(重みは 0 以上) | `vector<ll> dist = dijkstra(g, s);` |
| `bfs01` | 最短距離(重みが 0 か 1) | `vector<ll> dist = bfs01(g, s);` |
| `topological_sort` | トポロジカルソート | `vector<int> order = topological_sort(g);` 長さが `n` 未満なら閉路あり |
| `tree_diameter` | 木の直径 | `auto [d, u, v] = tree_diameter(g);` |
| `lca` | 最小共通祖先と、木の上の距離 | `LCA lca(g, root);` `lca.query(u, v)` `lca.dist(u, v)` |

`read_graph(n, m, directed, offset)` の後ろ2つは省略できます。

- `directed`:`true` で有向グラフ。省略すると無向グラフ。
- `offset`:入力の頂点番号から引く数。省略すると 1(1 始まりの入力)。0 始まりの入力なら 0。

### 探索(`search/`)

| 名前 | 内容 | 使い方 |
|---|---|---|
| `bisect` | めぐる式二分探索 | `ll x = bisect(ok, ng, [&](ll mid) { return 条件; });` 小数は `bisect_real` |
| `bit_search` | bit全探索 | `bit_search(n, [&](const vector<int>& chosen) { ... });` |
| `two_pointers` | 尺取り法 | 下の例を参照 |

`bisect` は「条件を満たす値のうち、いちばん `ng` に近いもの」を返します。`ok` と `ng` は、どちらが大きくても構いません。

```cpp
// a が昇順のとき、a[i] >= x となる最小の i (無ければ n)
ll i = bisect(n, -1, [&](ll mid) { return a[mid] >= x; });
```

`two_pointers` は、各左端 `l` について、区間 `[l, r)` が条件を満たす最大の `r` を返します。

```cpp
// 和が k 以下の区間 (a の要素は 0 以上)
ll sum = 0;
vector<int> right = two_pointers(
    n, [&](int i) { return sum + a[i] <= k; },  // i 番目を足しても条件を満たすか
    [&](int i) { sum += a[i]; },                // i 番目を足す
    [&](int i) { sum -= a[i]; });               // i 番目を外す
// 条件を満たす区間の個数は、right[l] - l の合計
```

### 累積和(`cumsum/`)

| 名前 | 内容 | 使い方 |
|---|---|---|
| `cumsum` | 1次元累積和 | `CumSum cs(a);` `cs.sum(l, r)`(`[l, r)` の和) |
| `cumsum2d` | 2次元累積和 | `CumSum2D cs(a);` `cs.sum(i1, j1, i2, j2)`(行 `[i1, i2)`、列 `[j1, j2)` の和) |
| `imos` | 1次元imos法 | `Imos im(n);` `im.add(l, r, x);` `vector<ll> v = im.build();` |
| `imos2d` | 2次元imos法 | `Imos2D im(h, w);` `im.add(i1, j1, i2, j2, x);` `auto v = im.build();` |

`add` の `x` を省略すると 1 を足します。

### 数学(`math/`)

| 名前 | 内容 | 使い方 |
|---|---|---|
| `sieve` | エラトステネスの篩 | `Sieve sv(n);` `sv.is_prime(x)` `sv.primes` `sv.factorize(x)` |
| `factorize` | 素因数分解(O(√n)) | `for (auto [p, e] : factorize(n)) { ... }` |
| `divisors` | 約数列挙(昇順) | `for (ll d : divisors(n)) { ... }` |
| `binomial` | 二項係数(mod つき) | `Binomial<mint> bc(n);` `bc.C(n, r)` `bc.P(n, r)` `bc.H(n, r)` |
| `matrix` | 行列の積・累乗(mod つき) | `Matrix a(n, vector<ll>(n, 0));` `a * b` `matpow(a, k)` |

- `binomial` の `mint` は ACL の modint です(`using mint = atcoder::modint998244353;`)。
- `matrix` の mod は、貼ったコードの中の `MOD` を書き換えます。
- 素因数分解を何度も行うときは `sieve`、大きな数を1回だけなら `factorize` が向いています。

### 幾何(`geometry/`)

| 名前 | 内容 | 使い方 |
|---|---|---|
| `angle_sort` | 偏角ソート(外積で比べる) | `angle_sort(ps);`(`ps` は `vector<pair<ll, ll>>`) `angle_less(a, b)`(a の偏角が b より小さいか) |

- 偏角は、x 軸の正の向きを 0 とし、反時計回りに [0, 2π) で数えます。原点 (0, 0) は先頭に来ます。偏角が同じ点どうしの順番は決まっていません。
- 座標は整数で、絶対値は 10^9 以下にします(外積が `long long` に収まる範囲)。この範囲なら誤差は出ません。
- 原点以外の点 c を中心にするときは、各点から c を引いてから並べます。
- 点に番号などが付いているときは、添字を並べます。

```cpp
// 添字を、p[i] の偏角の小さい順に並べる
vector<int> idx(n);
iota(idx.begin(), idx.end(), 0);
sort(idx.begin(), idx.end(), [&](int i, int j) { return angle_less(p[i], p[j]); });
```

### AHC(`ahc/`)

| 名前 | 内容 | 使い方 |
|---|---|---|
| `xorshift` | 速い乱数 | `XorShift rng;`(種を指定するなら `XorShift rng(seed);`) `rng.next_int(n)`(0 以上 n 未満) `rng.next_int(l, r)` `rng.next_double()`(0 以上 1 未満) `rng.next_double(l, r)` `rng.next_bool(p)`(確率 p で true) `rng.shuffle(v)` `rng.choice(v)` |
| `timer` | 経過時間 [秒] | `Timer timer;`(作った時点から) `Timer timer(program_start);`(プログラム開始から) `if (timer.elapsed() > 1.9) { break; }` |
| `param` | パラメータ(手元では環境変数で上書き) | `const double temp0 = param("temp0", 100.0);` |
| `stat` | 統計を標準エラーに出す(手元でだけ) | `stat("iter", iter);` → `[cpe] iter=123456` |
| `hill_climb` | 山登り法の雛形(先に `stat`・`timer`・`xorshift`) | 下の例を参照 |
| `annealing` | 焼きなまし法の雛形(先に `stat`・`timer`・`xorshift`) | `hill_climb` と同じ State で、`State best = anneal(state, 1.8, 2.0, 0.01);` |
| `beam_search` | ビームサーチの雛形(先に `stat`) | 下の例を参照 |
| `chokudai_search` | chokudai サーチの雛形(先に `stat`・`timer`) | `State best = chokudai_search(init, turns, 1, 1.8);`(State は `beam_search` と同じ形) |
| `fixed_vector` | 最大サイズ固定の vector | `FixedVector<int, 100> v;` `v.push_back(x);` `v[i]` `v.size()` `v.swap_remove(i);`(O(1) で消す。順番は変わる) |
| `index_set` | 0〜n-1 の整数の集合(すべて O(1)) | `IndexSet s(n);` `s.insert(x)` `s.erase(x)` `s.contains(x)` `s.random(rng)` `for (int x : s)` |
| `zobrist` | Zobrist ハッシュ(先に `xorshift`) | `Zobrist z(n, k);` `h ^= z(i, a) ^ z(i, b);`(位置 i の値を a から b に変えた) |

**AHC 用テンプレート(`AHC`)には、`timer`・`param`・`stat` と同じものが入っています。** それらのスニペットを重ねて貼っても、二重定義にはなりません(どちらも `#ifndef` で1回だけ有効になります)。テンプレートの `timer` はプログラム開始からの時間を測り、`TIME_LIMIT`(既定 1.9 秒)と比べて打ち切ります。

#### パラメータと統計(`param`・`stat`)

`cpe ahc run` との約束です。どちらも `LOCAL` が定義されているとき(手元)だけ働き、提出時は何もしません(`param` は既定値を返し、環境変数も読みません)。

```cpp
const double temp0 = param("temp0", 100.0);  // 手元で CPE_PARAM_temp0=50 なら 50.0、無ければ 100.0
const int width = param("width", 1000);      // 型は既定値の型 (100.0 → double、1000 → int、1000LL → ll)
...
stat("iter", iter);                          // 標準エラーに "[cpe] iter=123456" の1行
```

- 名前は英数字と `_` だけにします。環境変数の名前は `CPE_PARAM_` + 名前です。
- 環境変数の値が数値として読めないとき(int の既定値に `1.5` を渡したときなど)は、エラーを出して終了します。
- `stat` の小数は、読み戻すと同じ値になる最短の形で出ます(`0.1`、`1e+20` など)。

#### 山登り法 → 焼きなまし法(`hill_climb`・`annealing`)

焼きなまし法は「悪くなる変更も、ときどき受け入れる山登り法」です。2つは **同じ State** で動くので、まず山登りで State を書いて動かし、呼び出す関数を `anneal` に変えて温度を足せば、焼きなましになります。

1. 問題ごとに「状態」を表す構造体を書きます。用意するのは、スコアと3つの関数です。

   ```cpp
   struct State {
     vector<int> x;     // 解の中身 (問題に合わせる)
     double score = 0;  // 今のスコア (最初の状態のスコアを入れておく)

     // 近傍 (小さな変更) を1つ選んで返す。型は自由 (int、pair、構造体など)
     int random_move(XorShift& rng) {
       return rng.next_int(x.size());
     }
     // その変更をしたときの、スコアの変化量 (新しいスコア - 今のスコア)。状態は変えない
     double diff(int i) const {
       return x[i] == 0 ? 1 : -1;
     }
     // その変更を実際に行う (score は呼び出し側が更新するので、ここでは触らない)
     void apply(int i) {
       x[i] ^= 1;
     }
   };
   ```

2. まず山登り法で動かします。良くなる(か変わらない)変更だけを受け入れます。

   ```cpp
   State best = hill_climb(state, 1.8);  // 1.8 秒間。最後の状態 (= 最良) が返る
   ```

3. 同じ State のまま、関数を `anneal` に変えて、最初と最後の温度を足します。

   ```cpp
   // 1.8 秒間、温度を 2.0 から 0.01 まで下げながら探す。スコアが最良だった状態が返る
   State best = anneal(state, 1.8, 2.0, 0.01);
   ```

   温度は「受け入れてよい悪化の大きさ」の目安です。最初は `diff` の典型的な大きさくらい、最後はその 1/100 くらいから試し、`param` で手元から変えて調整します。山登りの結果から焼きなましを始める(`anneal(hill_climb(state, 0.5), 1.3, ...)`)こともできます。

スコアを最小化するときは、どちらにも `{.minimize = true}` を付けます(`diff` はそのまま「新 - 旧」)。

```cpp
State best = hill_climb(state, 1.8, {.minimize = true});
State best2 = anneal(state, 1.8, 2.0, 0.01, {.minimize = true});
```

- オプション(後ろの `{}`、書いたものだけ変わる。順番は下の並びのとおり):
  - `hill_climb`:`.minimize`(最小化。既定 false)、`.accept_equal`(スコアが変わらない変更を受け入れるか。既定 true)、`.check_interval`、`.seed`、`.name`(既定 `"climb"`)
  - `anneal`:`.minimize`、`.check_interval`(時刻を調べて温度を変える間隔 [反復回数]。既定 128。`diff` が重いなら小さく)、`.seed`(乱数の種)、`.name`(統計の名前の頭。既定 `"anneal"`)
- 終わると `stat` で、反復回数・受理した数・最良スコアを出します(`climb_iter`・`climb_accept`・`climb_best`、`anneal_iter`・`anneal_accept`・`anneal_best`)。
- `time_limit` は呼んだ時点から数えます。プログラム全体の残り時間で決めるなら `anneal(state, TIME_LIMIT - timer.elapsed(), ...)` のようにします(`timer` はテンプレートのもの)。
- 焼きなましでは、最良の状態を、ふつうは State を丸ごとコピーして取っておきます(最良から離れる直前にだけコピーします)。State が大きくてコピーが重いときは、`void save_best()`(今の状態を「最良」として必要な部分だけ取っておく)と `void restore_best()`(取っておいた状態に戻す。`score` は戻さなくてよい)の2つを State に足すと、コピーの代わりにそれを使います。山登りはこの2つを使わないので、足しても同じ State のまま両方に渡せます。
- 受理判定は `exp` を呼ばずに行います(乱数の対数を表で近似して、`diff / 温度 > log(乱数)` と比べる)。

#### ビームサーチ・chokudai サーチ(`beam_search`・`chokudai_search`)

状態を丸ごとコピーする素直な版です。答え(手順)も State の中に持たせます。

```cpp
struct State {
  int pos = 0;        // 状態の中身 (問題に合わせる)
  vector<int> moves;  // ここまでの手順
  double score = 0;   // 評価値
  uint64_t hash = 0;  // 書かなくてもよい。書くと、同じ hash の状態の重複を除く

  // 1手進めた状態を、すべて next に追加する (score と hash も入れる)
  void expand(vector<State>& next) const {
    for (int d : {-1, 1}) {
      State s = *this;
      s.pos += d;
      s.moves.push_back(d);
      s.score = -abs(s.pos - 5);
      s.hash = s.pos;
      next.push_back(s);
    }
  }
};

State best = beam_search(State(), 10, 100);             // 10 手、ビーム幅 100。評価値が最大の状態
State best2 = chokudai_search(State(), 10, 1, 1.8);     // 10 手、1回に1個ずつ、1.8 秒間
State best3 = beam_search(State(), 10, 100, {.minimize = true});  // 評価値を最小化
```

- `beam_search` は、各手数で評価値の良い `width` 個だけを残します。`hash` があると、同じ手数で同じ `hash` の状態は評価値が最良の1つだけを残します。
- `chokudai_search` は、手数ごとのキューから良い順に `width` 個ずつ展開することを、時間いっぱい(か、展開するものが無くなるまで)繰り返します。`hash` があると、同じ手数で同じ `hash` の状態は最初の1つだけを展開します。
- どちらも、`turns` 手まで届かなかったときは、届いた中で最も深い手数の最良の状態を返します。
- 差分更新型(状態を1つだけ持ち、進める・戻すで木をたどる版)は入れていません。

## 使用例:最短距離を求める

頂点数 `n`、辺数 `m` の重みつき無向グラフ(1 始まり)で、頂点 1 から頂点 `n` への最短距離を出力します。

```cpp
#include <bits/stdc++.h>
#include "graph/dijkstra.hpp"
using namespace std;
using ll = long long;

int main() {
  int n, m;
  cin >> n >> m;
  WGraph g = read_wgraph(n, m);     // 頂点番号から 1 を引いて読み込む
  vector<ll> dist = dijkstra(g, 0); // 頂点 1 は、0 始まりでは 0
  cout << dist[n - 1] << endl;      // 届かないときは -1
  return 0;
}
```

スニペットを使う場合は、`#include "graph/dijkstra.hpp"` の代わりに、`graph`、`dijkstra` の順に貼ります。

## テスト

各機能は、小さなランダム入力を作って、単純で確実な解き方と突き合わせる方法でテストしています(例:Dijkstra法 ↔ ワーシャルフロイド法、篩 ↔ 試し割り、二項係数 ↔ パスカルの三角形)。テストは `tests/test_<分野>.cpp` にあります。

```bash
cpe libtest
```

- 既定では、デバッグ用フラグ(配列外参照やオーバーフローを検出する設定)で実行します。`-r` を付けると通常のフラグで実行します。
- `cpe libtest graph` のように、名前の一部で対象を絞れます。
- テストの前に、各ヘッダが単体で読み込めること(ほかのヘッダを先に読んでいることに頼っていないこと)も確かめます。

## ライブラリを足す・直すとき

1. `library/<分野>/<名前>.hpp` を書きます。先頭は次の形にします。

   ```cpp
   #pragma once
   // @snippet 名前
   // @desc 候補に表示する説明
   #include "base.hpp"
   ```

   - `// @snippet` の行が無いファイルは、スニペットになりません(`base.hpp` がその例です)。
   - ほかのライブラリを使うときは `#include "graph.hpp"` のように書きます。スニペットにするときは、この行が取り除かれ、説明に `[先に貼る: graph]` が付きます。
   - `base.hpp` は、ライブラリを単体でコンパイルするための前置き(`bits/stdc++.h`、`using namespace std;`、`using ll`)です。スニペットではありません。
2. `tests/test_<分野>.cpp` にテストを足します。
3. `cpe libtest` で確かめます。
4. `cpe vscode` でスニペットを配り直します。

テンプレート(`templates/*.cpp`)も同じ仕組みでスニペットになります。`// @cursor` と書いた行が、貼り付けたあとのカーソル位置になります。

## 参考にしたサイト群
https://qiita.com/Chippppp/items/13150f5e0ea99f444d97
https://qiita.com/yuya296/items/7592d542196777f3aa1c
