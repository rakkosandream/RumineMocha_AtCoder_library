// === 約数全列挙 ===
// 計算量: O(√N)
// 返り値: 昇順にソートされた約数の vector
vector<ll> divisors(ll n) {
    vector<ll> ret;
    for (ll i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            ret.push_back(i);
            if (i * i != n) ret.push_back(n / i);
        }
    }
    sort(ret.begin(), ret.end());
    return ret;
}

/*
--- main関数内での書き方例 ---
auto divs = divisors(36); // {1, 2, 3, 4, 6, 9, 12, 18, 36}
for (auto d : divs) {
    // 処理
}
*/