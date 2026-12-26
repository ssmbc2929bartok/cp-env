#pragma once
// @snippet beam_search
// @desc ビームサーチの雛形 (状態をコピーする素直な版。最大化・最小化、hash で重複除去)
#include "base.hpp"
#include "stat.hpp"

// ビームサーチ: 1手ずつ、評価値の良い width 個の状態だけを残して進める。State に次の2つを用意する
//   double score;                              評価値 (いま着目している手数での良さ)
//   void expand(vector<State>& next) const;    1手進めた状態をすべて next に追加する (score も入れる)
// 次も書くと、同じ hash の状態は (同じ手数の中で) 評価値が最良のもの1つだけを残す
//   uint64_t hash;                             状態のハッシュ (zobrist などで作る)
// 状態を丸ごとコピーするので、手順 (答え) も State の中に vector などで持たせておく
//
//   State best = beam_search(init, turns, width);                      評価値を最大化
//   State best = beam_search(init, turns, width, {.minimize = true});  評価値を最小化
//   turns: 進める手数。width: 残す状態の数 (ビーム幅)
//   オプション: .minimize (既定 false)、.name (統計の名前の頭。既定 "beam"。beam_turn、beam_cand を出す)
// 戻り値: turns 手進めた状態の中で最良のもの。途中で次の状態が1つも無くなったら、そのときの最良
struct BeamOptions {
  bool minimize = false;
  const char* name = "beam";
};

template <class State>
State beam_search(const State& init, int turns, int width, BeamOptions opt = {}) {
  auto better = [&](const State& a, const State& b) {
    return opt.minimize ? a.score < b.score : a.score > b.score;
  };
  vector<State> beam = {init}, next;
  int turn = 0;
  ll candidates = 0;
  for (; turn < turns; turn++) {
    next.clear();
    for (const State& s : beam) {
      s.expand(next);
    }
    if (next.empty()) {
      break;
    }
    candidates += next.size();
    if constexpr (requires { (uint64_t)init.hash; }) {
      // 良い順に並べて、まだ出ていない hash のものを width 個まで取る
      sort(next.begin(), next.end(), better);
      unordered_set<uint64_t> seen;
      int k = 0;
      for (int j = 0; j < (int)next.size() && k < width; j++) {
        if (seen.insert(next[j].hash).second) {
          if (j != k) {
            next[k] = std::move(next[j]);
          }
          k++;
        }
      }
      next.resize(k);
    } else if ((int)next.size() > width) {
      nth_element(next.begin(), next.begin() + width, next.end(), better);
      next.resize(width);
    }
    swap(beam, next);
  }
  stat((string(opt.name) + "_turn").c_str(), turn);
  stat((string(opt.name) + "_cand").c_str(), candidates);
  return *min_element(beam.begin(), beam.end(), better);
}
