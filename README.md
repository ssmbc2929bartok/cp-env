# ばるとーく式競技プログラミング環境

Docker と VS Code Dev Containers で作る、C++ の競技プログラミング環境です。
コンテナの中に AtCoder と同じ GCC 15.2.0 と AtCoder Library(ACL)を入れ、`cpe` というコマンド1つで、サンプルのテストから提出用ファイルの作成までを行います。

対象:AtCoder(アルゴリズム・ヒューリスティック)、Codeforces、yukicoder、ICPC国内予選、作問(yukicoder)

## できること

- ブラウザ拡張 [Competitive Companion](https://github.com/jmerle/competitive-companion) から問題を受け取り、ソースとサンプルを自動で用意する
- サンプルを全部流して AC / WA / RE / TLE を表示する(`cpe test`。VS Code では Ctrl+Shift+B)
- 配列外参照や符号付きオーバーフローをデバッグ用フラグで検出し、原因の行を要約して表示する(`cpe test -d`)
- 愚直解と突き合わせて、出力が食い違う入力を乱数で探す(`cpe stress`)
- AHC で、公式のローカルテスト用ツールを使って多数のケースを並列に採点し、版ごとの結果を記録・比較する。ビジュアライザ、Optuna でのパラメータ調整、gprof でのプロファイルも使える(`cpe ahc`)
- `#include` を展開して、提出用の1ファイルを作る(`cpe bundle`)
- 自作ライブラリとテンプレートを、VS Code のスニペットとして呼び出す(原本の `.hpp` から自動生成)
- ジャッジごとのコンパイル設定を、フォルダ名から自動で選ぶ
- 生成AIの扱いが違う2つのコンテナ(アルゴリズム用・ヒューリスティック用)を使い分ける

提出はブラウザから行います(コマンドからの提出機能はありません)。

## 必要なもの

- [Docker Desktop](https://www.docker.com/products/docker-desktop/)
- [VS Code](https://code.visualstudio.com/) と拡張「Dev Containers」
- ブラウザ拡張 Competitive Companion

## セットアップ

1. このリポジトリを clone します。

   ```bash
   git clone https://github.com/ssmbc2929bartok/cp-env.git
   ```

2. 2つのフォルダの場所を、環境変数に登録します。どちらかが未設定だと、コンテナが起動しません。

   | 環境変数 | 内容 |
   |---|---|
   | `CP_CONTEST_DIR` | コンテストのソースを置くフォルダ(Dropbox などで同期しているフォルダでも可) |
   | `CP_PROBLEMS_DIR` | 作問用のフォルダ。コンテナの中では `sakumon/` として見えます(作問をしない場合は、空のフォルダで構いません) |

   Windows(PowerShell):

   ```powershell
   setx CP_CONTEST_DIR  "C:\path\to\contest"
   setx CP_PROBLEMS_DIR "C:\path\to\problems"
   ```

   macOS(`~/.zshenv`):

   ```bash
   export CP_CONTEST_DIR="$HOME/path/to/contest"
   export CP_PROBLEMS_DIR="$HOME/path/to/problems"
   ```

   登録したあとは、VS Code を完全に終了して開き直します。コンテナを開くときに `CP_CONTEST_DIR-is-not-set` などを含むエラーが出たら、VS Code から環境変数が見えていません。VS Code のウィンドウをすべて閉じてから開き直してください。

3. VS Code で `cp-env` フォルダを開き、コマンドパレットから「Dev Containers: コンテナーで再度開く」を実行して、使うコンテナを選びます。初回はイメージのビルドに時間がかかります(yuki-tool をソースからビルドするため)。

   | コンテナ | 用途 | 最初に開くフォルダ | ポート |
   |---|---|---|---|
   | `cp-env` | アルゴリズム(ABC・Codeforces・ICPC・作問など) | `contest/` | 10043 |
   | `cp-env for AHC` | ヒューリスティック(AHC) | `contest/AtCoder/AHC/` | 10044 |

4. コンテナ内のターミナルで、次の2つを実行します。

   ```bash
   cpe vscode
   ```

   ```bash
   cpe warmup
   ```

   - `cpe vscode`:VS Code のタスクとスニペットを、各作業フォルダの `.vscode/` に書き出します。
   - `cpe warmup`:`<bits/stdc++.h>` を先にコンパイルしておきます(以後のコンパイルが速くなります)。

5. Competitive Companion の設定で、カスタムポートに `10044` を足します(`10043` は最初から入っています)。

## 使い方

### 1問を解く流れ

1. ブラウザで問題のページを開き、Competitive Companion のボタンを押します。ソース(テンプレートから作成)とサンプルが保存されます。
2. ソースを書きます。保存すると `.clang-format` に従って自動で整形されます。
3. Ctrl+Shift+B でサンプルを流します(ターミナルからは `cpe test C.cpp`)。
4. 自作ライブラリや ACL の展開が必要なジャッジでは、`cpe bundle C.cpp` で提出用のファイルを作ります。
5. ブラウザから提出します。

サンプルの受信(`cpe listen`)は、コンテナの起動時に自動で始まります。ログは `/tmp/cpe-listen.log` です。動いていないときは、ターミナルで `cpe listen` を実行してください。

### コマンド

| コマンド | 内容 |
|---|---|
| `cpe test [ソース]` | `tests/<ソース名>/` のケースを全部流して判定する。`-d` デバッグ用フラグ、`-c` ケースを絞る、`-e` 小数の許容誤差(既定 1e-6)、`-t` 時間制限 |
| `cpe run [ソース]` | コンパイルして実行し、標準入力をそのまま渡す。`-i` で入力ファイルかケース名(`sample-1` など)を指定 |
| `cpe add [ソース]` | 自作の入力 `custom-N.in` を足す(ターミナルに貼り付けて Ctrl+D)。`-o` で期待する出力も足す |
| `cpe new <ファイル>...` | テンプレートからソースを作る。`-t` でテンプレート名を指定 |
| `cpe stress <解> <愚直解> <生成器>` | 生成器に通し番号を渡して入力を作り、2つの出力が食い違うまで回す。見つけた入力は `stress-N.in` / `.out` に保存する |
| `cpe bundle [ソース]` | `#include "..."` を展開して `submit/<ソース名>.cpp` を作り、提出先と同じ条件でコンパイルできるかを確かめる |
| `cpe build [ソース]` | コンパイルだけする |
| `cpe libtest [名前...]` | 自作ライブラリのテスト(`tests/test_*.cpp`)を実行する。`-r` で通常のフラグ |
| `cpe warmup` | `<bits/stdc++.h>` を全設定分、先にコンパイルしておく |
| `cpe listen` | Competitive Companion からサンプルを受け取って保存する |
| `cpe fetch <ソース>` | 次に受信する1問を、URL から決まる場所ではなく、指定したソースの問題として保存する |
| `cpe focus [フォルダ...]` | VS Code のエクスプローラーに、指定したフォルダだけを表示する。引数なしでふだんの表示、`--all` ですべて表示 |
| `cpe vscode` | タスク(`vscode/` の原本)と、`library/`・`templates/` から作ったスニペットを、各作業フォルダの `.vscode/` に書き出す |
| `cpe ahc setup [URL か zip]` | AHC の問題フォルダを準備する(公式ツールの取得・ビルド、入力の生成)。下の「AHC のローカルテスト」 |
| `cpe ahc run [ソース]` | AHC の全ケースを並列に実行・採点し、`runs/` に記録する |
| `cpe ahc gen`・`list`・`show`・`cmp` | 入力の作り直し、記録の一覧・詳細・比較 |
| `cpe ahc vis`・`tune`・`prof` | ビジュアライザで描く、パラメータを Optuna で探す、gprof で関数ごとの時間を調べる |

- `[ソース]` を省略すると、今いるフォルダで最後に保存した `.cpp` を使います。拡張子 `.cpp` も省略できます(`cpe test C`)。
- `cpe b`・`cpe t`・`cpe r` は、それぞれ `build`・`test`・`run` の短い書き方です。
- ソースと読み込んだファイルが前回から変わっていなければ、コンパイルを省略します(`-f` で強制)。
- 実行ファイルは `~/.cache/cpe/` に置くので、コンテスト用のフォルダには入りません。
- 期待する出力(`.out`)が無いケースは、判定せずに出力だけを表示します。

VS Code のタスク(「タスクの実行」から選ぶ):`cpe: test`(Ctrl+Shift+B)、`cpe: test (debug)`、`cpe: build`、`cpe: bundle`、`cpe: run`、`cpe: fetch`、`cpe: ahc run`、`cpe: ahc vis`、`cpe: ahc prof`(後ろの2つは seed を聞かれます)、`cpe: add`

### フォルダの並び

ソースはコンテストごとのフォルダに並べ、テストケースは同じフォルダの `tests/<ソース名>/` に置きます。

```
contest/AtCoder/ABC/478/
├─ C.cpp
├─ submit/C.cpp          cpe bundle が作る提出用ファイル
└─ tests/C/
    ├─ sample-1.in, sample-1.out
    ├─ custom-1.in       自作の入力
    └─ problem.json      時間制限・URL・インタラクティブかどうか
```

受信した問題の保存先は、URL から決まります。

| サイト | ソースの保存先 |
|---|---|
| AtCoder(`abc478` など「英字3文字+数字」のコンテスト) | `AtCoder/ABC/478/C.cpp` |
| AtCoder(それ以外。`typical90` など) | `AtCoder/Others/typical90/AB.cpp` |
| Codeforces | `Codeforces/2100/A.cpp` |
| yukicoder | `yukicoder/3000.cpp` |
| その他 | `Others/<サイト>/<問題名>.cpp` |

2つのコンテナを同時に開いているときは、AHC の問題はヒューリスティック用、それ以外はアルゴリズム用のコンテナが保存します。

### 好きな名前のファイルで解く(精進など)

過去問を自分で決めた場所と名前(例:`AtCoder/drill/BS/11.cpp`)で解きたいときは、`cpe fetch` を使います。次に受信する1問だけが、URL から決まる場所ではなく、指定したファイルの問題として保存されます。

1. ファイルを作って開きます(無ければ、受信したときにテンプレートから作られます)。
2. タスク「cpe: fetch」を実行します(ターミナルからは `cpe fetch AtCoder/drill/BS/11.cpp`)。
3. ブラウザで問題のページを開き、Competitive Companion のボタンを押します。

サンプルは、そのファイルと同じフォルダの `tests/11/` に入ります。あとは Ctrl+Shift+B でいつもどおりテストできます。300秒以内に届かなければ取り消され、次の受信は通常どおりの場所に保存されます。

### 表示するフォルダを絞る

エクスプローラーに、今解いているフォルダだけを表示できます。ウィンドウを開き直す必要はなく、実行するとすぐ切り替わります。

```bash
cpe focus AtCoder/ABC
```

| コマンド | 表示されるもの |
|---|---|
| `cpe focus AtCoder/ABC` | 指定したフォルダだけ。それ以外は、`cp-env` 直下の `library` や `tools` なども含めてすべて隠します |
| `cpe focus` | ふだんの表示。`.vscode` と `.devcontainer` だけを隠します |
| `cpe focus --all` | すべて。環境の手入れで `.vscode` や `.devcontainer` を見たいとき用です |

- `cpe focus abc` や `cpe focus drill` のように、途中を省いた名前でも指定できます(大文字と小文字は区別しません)。
- `cpe focus drill AtCoder/ABC/478` のように、複数を指定できます。`cpe focus sakumon` のように、`cp-env` 直下のフォルダにも絞れます。
- 絞っている間に、隠れた場所の問題を受信すると、その問題のフォルダも表示に加わります。
- 隠すのはエクスプローラーの表示だけです。`.vscode` を隠していても、タスクやスニペットは今までどおり使えます。
- 設定はコンテナの中(VS Code のリモート設定の `files.exclude`)に書きます。コンテスト用のフォルダ(Dropbox)には何も書かないので、ほかの PC には影響しません。コンテナをリビルドすると、ふだんの表示に戻ります。
- VS Code で一番上に開くフォルダは、`cp-env`・`contest`・`contest/AtCoder/AHC`(ヒューリスティック用)のどれかを想定しています。

### AHC のローカルテスト

AHC では、問題ページの「ローカル版」の公式ツール(入力生成 `gen`、ビジュアライザ `vis`、対話型の回はジャッジ役の `tester`)を使い、多数のケースをまとめて採点します。公式ツールは Rust で書かれているので、コンテナの中でビルドします(イメージに Rust が入っています)。

1. 問題フォルダ(例:`AtCoder/AHC/074/`。Competitive Companion で受信すると作られます)に移り、準備します。スコアの向き(`--min` は小さいほど良い、`--max` は大きいほど良い)は、問題文の「スコア」の節で確かめて指定します。

   ```bash
   cpe ahc setup --min
   ```

   受信済みなら、問題ページの URL を `tests/*/problem.json` から読み、zip を取得して `tools/` に展開し、ビルドして、入力 `in/0000.txt`〜`in/0099.txt` を作ります。URL(`cpe ahc setup https://atcoder.jp/contests/ahc074/tasks/ahc074_a --min`)や、ブラウザで保存した zip のパス(`cpe ahc setup ~/Downloads/xxxx.zip --min`)も渡せます。開催中のコンテストなど、ページを見るのにログインが必要なときは、zip をブラウザで保存して渡します。

2. 解を書いて、全ケースを流します(VS Code ではタスク「cpe: ahc run」)。

   ```bash
   cpe ahc run A.cpp -m "貪欲の初版"
   ```

   ケースを並列に実行して採点し、`runs/0001/` などに記録します。表示されるのは、件数、失敗数、合計・平均スコア、最長時間、相対スコア(ケースごとに「これまでの全記録中の最良」に対する比をとった平均。1 が最良、失敗は 0)、最良を更新したケース数、直前の記録との勝ち・負けです。

3. 記録を見比べます。

   | コマンド | 内容 |
   |---|---|
   | `cpe ahc list` | 記録の一覧。相対スコアが最良の記録に `*` |
   | `cpe ahc show [記録]` | ケース別の表。既定は相対スコアの悪い順に20件、`-a` で全件 |
   | `cpe ahc cmp [記録A] [記録B]` | 共通のケースで比べる(既定は1つ前と最後)。良くなった・悪くなったケース |
   | `--by 列`(`show`・`cmp`) | 入力ファイル1行目の「列」番目の数でケースを分けて集計する(例:`--by 1` で N の大小別) |

   記録は番号(`7`)、`last`、`prev`、`best` で指定します。

`cpe ahc run` のおもな指定:`-n 件数`(seed 0 から)、`-c 0-9,15`(seed を指定)、`-j 並列数`、`-t 秒`、`-m メモ`、`-P 名前=値`(パラメータ。複数可)、`-x`(記録に残さず `runs/scratch/` に上書き)、`-d`(デバッグ用フラグ・時間制限10倍・記録なし。RE の原因の行を表示)。

**パラメータと統計**(`library/ahc/` の `param`・`stat` と同じ約束です)

- `-P temp_start=100` は、環境変数 `CPE_PARAM_temp_start=100` として解に渡します(対話型でも tester から解に引き継がれます)。解は `LOCAL` のときだけ読みます(`param("temp_start", 100.0)`)。指定したパラメータは記録に残り、`list` にも出ます。外から引き継いだ `CPE_PARAM_*` は消してから渡すので、記録と食い違いません。
- 解が標準エラーに `[cpe] iter=12345` の形の行(行全体がこの形)を出すと、ケースごとに集めて記録し、要約と `show` に名前ごとの平均・最小・最大を出します(同じ名前が何度も出たら最後の値)。`show --by` では、入力の大きさ別の平均も出ます。

**ビジュアライザ**:`cpe ahc vis [記録] -c seed` で、ローカルの `vis` に入力と出力を渡して描き、`runs/<記録>/vis/<seed>.html` に保存します(seed を省くと、相対スコアがいちばん悪いケース)。Web 版ビジュアライザの URL(`setup` が問題ページから見つけたら `ahc.toml` の `visualizer` に保存)と、貼り付ける入力・出力ファイルの場所も表示します。記録には `scratch` も指定できます。

**パラメータ調整**:探す範囲を `ahc.toml` に書き、`cpe ahc tune` で Optuna(TPE)に探させます。

```toml
[tune]
temp_start = [1.0, 1000.0, "log"]   # 下限, 上限, 種類 ("float"・"log"・"int")
width = [1, 50, "int"]
```

```bash
cpe ahc tune A.cpp -n 50 -c 0-19
```

- 1回の試行で、選んだケースを全部流します。目的は相対スコアの平均(基準は記録済みのケースごとの最良。記録の無いケースは最初の試行のスコア)で、失敗は 0 です。
- 試行は `runs/` の履歴に入れず、`tune/0001/tune.json` に、試行ごとのパラメータと値、最良を保存します。Ctrl+C で止めても、終わった試行までは残ります。
- 最後に、最良のパラメータで全ケースを流すコマンド(`cpe ahc run A.cpp -P …`)を表示します。選んだケースに合わせすぎていないか、全ケースで確かめてください。提出するときは、ソースの `param` の既定値を書き換えます(本番では環境変数を読みません)。
- `-P 名前=値` で、探さずに固定するパラメータを指定できます。`--seed` で Optuna の乱数の種を固定できます。

**プロファイル**:`cpe ahc prof [ソース] -c seed` で、`-pg` を付けた別の実行ファイルを1ケース実行し(対話型は tester 経由)、gprof の関数ごとの時間の上位を表示します。全体(呼び出しの関係を含む)は `prof/<ソース名>_<seed>.txt` に保存します。`-O2` では小さな関数がインライン展開されて表に出ないので、分けて見たい関数には `__attribute__((noinline))` を付けます。計測は 0.01 秒単位です。

- 対話型かどうかは、ビルドされたツールに `tester` があるかで決まります。対話型では `tester <解> < 入力 > 出力` で実行し、`tester` が標準エラーに出す `Score = N` を読みます。非対話型では、解を実行してから `score`(無ければ `vis`)で採点します。
- 古い回(AHC003 など)の `tester` は、入力ファイルを引数で渡す形(`tester 入力 <解> > 出力`)です。`setup` が公式ツールの README の使い方から見分けて、`ahc.toml` に `tester = "stdin"`(今の形)か `tester = "file"`(古い形)を書きます。見分け違いのときは手で直せます(`run`・`tune`・`prof` のすべてがこの値に従います)。
- 古い回の問題ページには、「入力データ」の zip や、Python 製の古いツールの zip が並んでいることがあります。`setup` はリンクの文言で有望な順に並べ、`Cargo.toml` のある最初の zip を使います(`_windows.zip` は使いません)。
- ソースのあるフォルダも `#include` の探し先に入ります(`g++ -I<ソースのフォルダ>` と同じ)。`src/` の下のヘッダの中で `#include "lib/x.hpp"` のように書く本のサンプルなども、そのままコンパイルでき、`cpe bundle` でも同じ順で探して展開します。自作ライブラリ(`library/`)と同じ名前なら、自作ライブラリが優先です。
- 状態は `OK`・`TLE`(時間制限を超えた。2倍+1秒で強制終了)・`RE`・`WA`(スコアが読めないか 0 以下)です。`OK` 以外は失敗として扱い、合計・平均スコアには含めません。
- 時間は、手元の PC で並列に動かしたときの値です。ジャッジとは速さが違うので目安にしてください(Mac の ARM では特に)。
- Ctrl+C で止めると、実行中のプロセスをすべて止め、記録は残しません。

問題フォルダの中身:

```
contest/AtCoder/AHC/074/
├─ A.cpp
├─ ahc.toml        この問題の設定(objective = "min"/"max"、time_limit、cases、jobs、visualizer、tester、[tune])。手で書き換えてよい
├─ tools/          公式ツール(zip を展開したもの)
├─ in/             入力(0000.txt …。番号が seed)
├─ runs/
│   ├─ 0001/       記録:ソースの写し、run.json(日時・メモ・パラメータ・ケースごとのスコア・状態・時間・統計)、out/、err/、vis/
│   └─ scratch/    記録に残さない実行(-x、-d)の結果。毎回上書き
├─ tune/0001/      パラメータ調整の結果(tune.json)とソースの写し
└─ prof/           プロファイルの結果
```

公式ツールのビルド結果は、コンテスト用のフォルダの外(`~/.cache/cpe/ahc/`)に置きます。別の PC で、Dropbox から同期した問題フォルダを使うときは、`cpe ahc setup`(引数なし)でビルドだけやり直します(`cpe ahc run` も、ビルドが無ければ自動でビルドします)。

2026-12-26 に、AHC074 の公式ツール(対話型)で `setup`・`run`・`list`・`show`・`cmp`・`vis`・`tune`・`prof` を、AHC032 の公式ツール(非対話型)で `setup`・`run`・`vis` を確かめました。書籍「AHC入門」のサンプル(2章 intro-heuristics、3章 AHC021、4章 AHC002、5章 AHC015、6章 AHC003(古い形の対話型))も、章のフォルダで `cpe ahc setup <問題ページの URL> --max` と `cpe ahc run src/<ソース>` で動きます(6章は、本の `do_all.sh` と同じ手順の実行とスコアが一致)。

長期AHCで生成AIを使うときの注意:AHC のルールでは、AI がテストケースを自動で実行して候補を生成・選別する使い方は禁止事項に当たりえます。`cpe ahc` は(`tune` を含めて)、自分で実行して結果を見るための道具です。`tune` の Optuna は生成AIではない探索の道具ですが、使うときは自分で実行してください。

## ライブラリとテンプレート

### ライブラリ(`library/`)

グラフ(BFS・Dijkstra法・LCA など)、累積和、二分探索、素因数分解、二項係数、AHC 用の乱数や焼きなまし法の雛形などを、1ファイル1機能で置いています。一覧と使い方は [library/README.md](library/README.md) にあります。

使い方は2通りです。

- **スニペットで貼る**:`.cpp` で名前(`dijkstra` など)を打って候補から選ぶと、中身が貼り付けられます。そのまま提出できます。
- **`#include` で読み込む**:`#include "graph/dijkstra.hpp"` と書き、提出の前に `cpe bundle` で1ファイルに展開します。

UnionFind・セグメント木・modint などは、AtCoder Library を使います。

### テンプレート(`templates/`)

| ファイル | スニペット名 | 用途 |
|---|---|---|
| `atcoder.cpp` | `AtCoder` | AtCoder の標準 |
| `acl.cpp` | `ACL` | `using namespace atcoder;` と `mint` つき |
| `interactive.cpp` | `interactive` | インタラクティブ問題(出力は `endl`) |
| `codeforces.cpp` | `Codeforces` | 複数テストケース(`solve()` を T 回呼ぶ) |
| `ahc.cpp` | `AHC` | AHC |
| `yukicoder.cpp` | `yukicoder` | yukicoder |
| `icpc.cpp` | `ICPC` | データセットを終わりまで繰り返す |
| `validator.cpp` | `validator` | 作問用の validator(testlib) |
| `generator.cpp` | `generator` | 作問用の generator(testlib)。`cpe stress` の生成器にも使える |

- `validator.cpp`・`generator.cpp` 以外のテンプレートには、末尾にこのリポジトリの URL を入れています(下の「生成AIの扱い」)。
- 問題を受信したときと `cpe new` では、設定名と同じ名前のテンプレートが自動で選ばれます(`AtCoder/` の下なら `atcoder.cpp`、`Codeforces/` の下なら `codeforces.cpp`)。インタラクティブ問題の受信時は `interactive.cpp` です。
- それ以外は、`cpe new A.cpp -t acl` のように名前で指定するか、スニペットで呼び出します。

### テスト

ライブラリは、小さなランダム入力で愚直な解法と突き合わせるテストを `tests/` に置いています。`cpe libtest` で全部を実行します。

## 設定を変える

| 変えたいもの | 場所 |
|---|---|
| ジャッジ別のコンパイル設定 | `profiles.toml` |
| ソースを新しく作るときのテンプレート | `templates/<設定名>.cpp`(無ければ `templates/default.cpp`。インタラクティブ問題の受信時は `templates/interactive.cpp` を優先) |
| ライブラリとスニペット | `library/<分野>/<名前>.hpp`(変更後に `cpe libtest` と `cpe vscode`) |
| 整形のルール | `.clang-format` |
| VS Code のタスク | `vscode/tasks.json`(変更後に `cpe vscode`) |
| コンテナの設定 | `.devcontainer/devcontainer.json` と `.devcontainer/ahc/devcontainer.json` の両方 |
| イメージに入れるもの | `Dockerfile` |

コンパイル設定は、ソースのパスに含まれるフォルダ名で決まります(`-p 設定名` で指定もできます)。すべて `-std=gnu++23 -Wall -Wextra -DLOCAL` を付けます。

| 設定 | フォルダ名 | 追加のフラグ | `cpe bundle` での ACL |
|---|---|---|---|
| `ahc` | `AHC` | `-O2 -march=native -ftrivial-auto-var-init=zero` | そのまま |
| `atcoder` | `AtCoder` | 上と同じ + `-fconstexpr-*`(AtCoder 本番と同じ値) | そのまま |
| `codeforces` | `Codeforces` | `-O2` | 展開する |
| `yukicoder` | `yukicoder` | `-O2` | そのまま |
| `icpc` | `ICPC` | `-O2` | 展開する |
| `setter` | `sakumon` | `-O2` | 展開する |

`-d` を付けると、追加のフラグの代わりにデバッグ用フラグ(`-g -O0 -fsanitize=address,undefined -D_GLIBCXX_DEBUG` など)を使います。

## 生成AIの扱い

コンテストのルールに合わせて、エディタ内の生成AIをコンテナごとに切り替えています。

| コンテナ | 設定 |
|---|---|
| `cp-env`(アルゴリズム用) | エディタのAI機能をすべて無効 |
| `cp-env for AHC`(ヒューリスティック用) | GitHub Copilot の補完と Next Edit Suggestions だけ有効(C++ のみ)。エージェントは無効。見分けやすいよう、ステータスバーがオレンジ色になります |

- ヒューリスティック用の設定は、短期AHCのルール(指定された補完機能だけ可)に合わせています。
- ルールは更新されます。コンテストの前に、[AtCoder生成AI対策ルール](https://info.atcoder.jp/entry/llm-rules-ja)・[短期AHCのルール](https://info.atcoder.jp/entry/short-ahc-llm-rules-ja)・[長期AHCのルール](https://info.atcoder.jp/entry/ahc-llm-rules-ja) の最新版を確認してください。Codeforces など、ほかのサイトのルールも各サイトで確認してください。
- このリポジトリには、生成AI(Claude)を使って書いたコードが含まれます(`tools/cpe`、`library/`、`tests/`、`templates/` の一部)。

**事前に用意したコードの URL**

AtCoder では、コンテストの前に生成AIで作ったコードを使うとき、次の2つが条件です。ABC・ARC・AGC は2026-10-14版のルールから、短期AHCはそれ以前からの条件です。

- コンテストの開始前に、Web 上に公開しておく
- 提出するコードに、参照 URL を付ける

このリポジトリは公開しているので、1つ目は push 済みであれば満たせます。2つ目のために、次のようにしています。

- コンテスト用のテンプレート(`validator.cpp`・`generator.cpp` 以外)の末尾に、`// Pre-written library: <このリポジトリの URL>` の行を入れています。AtCoder 以外のサイトでも、公開済みのコードだと示せます。
- `cpe bundle` は、自作ライブラリを展開した場所ごとに、そのファイルの URL をコメントで入れます。展開したライブラリに、まだ push していない変更があるときは警告します(origin の内容と、最後に fetch・push した時点で比べます)。
- テンプレートを使わずにライブラリを貼ったときや、テンプレートの URL の行を消したときは、自分で URL を書き足してください。
- ライブラリやテンプレートを変えたときは、コンテストの開始前に push してください。開始後に push したものは、事前に公開したことになりません。

## 入っているもの

| 部品 | 版 |
|---|---|
| GCC | 15.2.0(公式イメージ `gcc:15.2.0`) |
| AtCoder Library | v1.6 |
| testlib | 0.9.45(コミット `1e4e8a2` に固定。`Dockerfile` の `TESTLIB_COMMIT`) |
| yuki-tool | v0.5.0 |
| Rust | ビルド時の stable(rustup の minimal。yuki-tool のビルドに使ったものを、AHC の公式ツールのビルド用に本体にも入れています) |
| Optuna | Debian の `python3-optuna`(2026-12 時点で 4.1.0。`cpe ahc tune` 用) |
| そのほか | Python 3、gdb、gprof(binutils)、clang-format、git |

ACL・testlib・yuki-tool・Rust・Optuna は、イメージのビルド時に取得します。このリポジトリには含めていません。AHC の公式ツールが使うクレートは、初めてビルドするときに取得し、キャッシュ用のボリューム(`/root/.cache/cargo`)に置きます。

コンテナの中の VS Code には、次の拡張機能が自動で入ります(`devcontainer.json` の `extensions`)。ホストの VS Code に入れている拡張機能のうち、コンテナの中で動く種類のものは、コンテナには入りません。使いたいものは、拡張機能ビューの「Dev Container にインストール」で入れるか、`extensions` に足してください。

| 拡張機能 | 用途 |
|---|---|
| C/C++(`ms-vscode.cpptools`) | 補完、エラーの表示、整形 |
| Markdown All in One(`yzhang.markdown-all-in-one`) | Markdown の数式の色分けと、`\frac` などの候補(作問の問題文やメモ用) |

## 動作確認した環境

- Windows 11 + Docker Desktop(WSL 2)+ VS Code の Dev Containers 拡張
- macOS(Apple Silicon)+ Docker Desktop + VS Code の Dev Containers 拡張。コンテナは ARM で動くため、`-march=native` や AVX2 などの x86 向け `#pragma` は AtCoder 本番(x86-64)と同じには動きません。実行速度は参考程度にしてください。

## ライセンス

[CC0 1.0 Universal](LICENSE)。ライセンス上の表示の義務はないので、提出コードにそのまま貼り付けて使えます。

例外として、`library/ahc/edge_beam.hpp`(差分更新ビームサーチ)だけは MIT ライセンスです(Copyright (c) 2026 Eita Aoki。取得元は [thun-c/ahc_book_samples](https://github.com/thun-c/ahc_book_samples))。提出コードに含めるときは、ファイル先頭の著作権表示とライセンス文(`// ==== LICENSE BEGIN ====` 〜 `// ==== LICENSE END ====`)を消さないでください。

ただし、ライセンスとは別に、コンテストのルールで URL の記載が必要な場合があります。AtCoder では、生成AIで作ったコードを使うときは、他人が作ったものでも参照 URL を付けることが条件です(上の「生成AIの扱い」)。
