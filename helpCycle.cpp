// === 有向グラフの閉路検出・復元 (DFS) ===
// 計算量: O(V + E)
// G: 有向グラフ, N: 頂点数
// 返り値: 閉路を構成する頂点リスト (向き順、先頭と末尾は重複しない)
//         閉路がない場合は空の vll を返す
vll find_cycle(const vvll &G, ll N) {
    // 0: 未訪問, 1: 探索中(現在のパス上), 2: 探索完了
    vll state(N, 0);
    vll path;  // 現在のDFSパス
    vll cycle; // 見つかった閉路

    auto dfs = [&](auto &self, ll v) -> bool {
        state[v] = 1;
        path.push_back(v);

        for (ll next : G[v]) {
            if (state[next] == 1) {
                // 探索中の頂点に戻ってきた -> 閉路を復元
                rrep(i, (ll)path.size() - 1, 0) {
                    cycle.push_back(path[i]);
                    if (path[i] == next) break;
                }
                reverse(ALL(cycle));
                return true;
            }
            if (state[next] == 0) {
                if (self(self, next)) return true;
            }
        }

        path.pop_back();
        state[v] = 2;
        return false;
    };

    rep(i, N) {
        if (state[i] == 0) {
            if (dfs(dfs, i)) return cycle;
        }
    }
    return {}; // 閉路なし
}

/*
--- main関数内での書き方例 ---
LL(N, M);
vvll G(N);
rep(i, M) {
    LL(u, v);
    u--; v--; // 0-indexed
    G[u].push_back(v); // 有向グラフ
}

vll cycle = find_cycle(G, N);
if (cycle.empty()) {
    pr(-1); // 閉路が存在しない場合
} else {
    pr((ll)cycle.size());
    for (ll &v : cycle) v++; // 1-indexed に戻す
    prvec(cycle);
}
*/
