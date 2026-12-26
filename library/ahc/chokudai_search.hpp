#pragma once
// @snippet chokudai_search
// @desc chokudai サーチの雛形 (時間いっぱい、各手数から少しずつ展開する。State は beam_search と同じ形)
#include "base.hpp"
#include "stat.hpp"
#include "timer.hpp"

// chokudai サーチ: 手数ごとに優先度つきキューを持ち、浅い手数から順に、各キューの良い方から width 個ずつ
// 展開することを、時間いっぱい (か、展開するものが無くなるまで) 繰り返す。
// ビーム幅を決めなくても、時間に合わせて探索の広さが決まる。State は beam_search と同じ形
//   double score;                              評価値
//   void expand(vector<State>& next) const;    1手進めた状態をすべて next に追加する (score も入れる)
//   uint64_t hash;                             (書かなくてもよい) 同じ手数で同じ hash の状態は、最初の1つだけ展開する
//
//   State best = chokudai_search(init, turns, 1, 1.8);                      評価値を最大化
//   State best = chokudai_search(init, turns, 1, 1.8, {.minimize = true});  評価値を最小化
//   turns: 進める手数。width: 1回にキュー1つから展開する数 (ふつうは 1〜数個)。time_limit: 使う時間 [秒]
//   オプション: .minimize (既定 false)、.name (統計の名前の頭。既定 "chokudai"。chokudai_pass、chokudai_expand を出す)
// 戻り値: turns 手進めた状態の中で最良のもの。そこまで届かなかったら、届いた中で最も深い手数の最良
//         (展開済みの状態は残らないので、どこにも無ければ init)
struct ChokudaiOptions {
  bool minimize = false;
  const char* name = "chokudai";
};

template <class State>
State chokudai_search(const State& init, int turns, int width, double time_limit, ChokudaiOptions opt = {}) {
  constexpr bool hashed = requires { (uint64_t)init.hash; };
  Timer timer;
  auto worse = [&](const State& a, const State& b) {  // キューの先頭に最良が来るようにする比較
    return opt.minimize ? a.score > b.score : a.score < b.score;
  };
  using Queue = priority_queue<State, vector<State>, decltype(worse)>;
  vector<Queue> que(turns + 1, Queue(worse));
  vector<unordered_set<uint64_t>> expanded(hashed ? turns : 0);
  que[0].push(init);
  vector<State> next;
  ll passes = 0, expansions = 0;
  bool progress = true, timeout = false;
  while (progress && !timeout) {
    progress = false;
    passes++;
    for (int t = 0; t < turns && !timeout; t++) {
      for (int k = 0; k < width && !que[t].empty();) {
        if (timer.elapsed() >= time_limit) {
          timeout = true;
          break;
        }
        State s = que[t].top();
        que[t].pop();
        if constexpr (hashed) {
          if (!expanded[t].insert(s.hash).second) {
            continue;
          }
        }
        k++;
        progress = true;
        expansions++;
        next.clear();
        s.expand(next);
        for (State& c : next) {
          que[t + 1].push(std::move(c));
        }
      }
    }
  }
  stat((string(opt.name) + "_pass").c_str(), passes);
  stat((string(opt.name) + "_expand").c_str(), expansions);
  for (int t = turns; t >= 0; t--) {
    if (!que[t].empty()) {
      return que[t].top();
    }
  }
  return init;
}
