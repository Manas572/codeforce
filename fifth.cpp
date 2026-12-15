#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

#define fast_io ios::sync_with_stdio(false); cin.tie(nullptr);
#define prt(x) cout << x << '\n'
#define ll long long
#define tc ll t; cin >> t; while(t--)
#define vin(v, n) for (ll i = 0; i < n; ++i) cin >> v[i]
#define vout(v) for (auto &x : v) cout << x << ' '; cout << '\n'
#define all(x) x.begin(), x.end()
#define stv(v) sort(v.begin(), v.end())
#define rep(i, a, l) for (ll i = a; i < l; ++i)
#define rev(i, a, l) for (ll i = a; i >= l; --i)
#define chmin(a, l) (a = std::min(a, l))
#define chmax(a, l) (a = std::max(a, l))
#define INF 4e18
#define MOD 1000000007
#define MAXN 1000000

typedef vector<ll> vll;
typedef pair<ll,ll> pll;
typedef vector<pll> vpll;

// -------- PBDS --------
template <typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

template <typename T>
using ordered_multiset = tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;

// -------- Binary Exponentiation --------
ll modpow(ll a, ll e, ll m = MOD) {
    a %= m;
    ll res = 1;
    while (e > 0) {
        if (e & 1) res = (res * a) % m;
        a = (a * a) % m;
        e >>= 1;
    }
    return res;
}

// -------- Modular Inverse --------
ll modinv(ll a, ll m = MOD) {
    return modpow(a, m - 2, m);
}

// -------- Combinatorics --------
vll fact, invfact;

void init_combinatorics(int n = MAXN) {
    fact.assign(n + 1, 1);
    for (int i = 1; i <= n; ++i)
        fact[i] = fact[i - 1] * i % MOD;

    invfact.assign(n + 1, 1);
    invfact[n] = modinv(fact[n]);
    for (int i = n; i >= 1; --i)
        invfact[i - 1] = invfact[i] * i % MOD;
}

ll nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return fact[n] * invfact[r] % MOD * invfact[n - r] % MOD;
}

ll H, W, K, lim;
vector<vector<vll>> bt, tp;
vector<vll> bh, bv;
vll rv, mch;
unordered_set<string> vis;
void fun1(ll id, string &s) {
    vpll p = {{0, 0}};
    ll x = 0, y = 0, i = 0, sl = s.size();
    do {
        char d = s[i++];
        ll v = 0;
        do { v = v * 10 + (s[i++] - '0'); } while (i < sl && isdigit(s[i]));
        if (d == 'N') y += v; else if (d == 'S') y -= v;
        else if (d == 'E') x += v; else x -= v;
        p.push_back({x, y});
    } while (i < sl);
    ll x0 = INF, x1 = -INF, y0 = INF, y1 = -INF, ps = p.size();
    i = 0;
    do { chmin(x0, p[i].first); chmax(x1, p[i].first); chmin(y0, p[i].second); chmax(y1, p[i].second); ++i; } while (i < ps);
    ll bw = x1 - x0, hh = y1 - y0;
    vector<vll> g(hh, vll(bw + 1, 0));
    i = 0;
    do {
        if (p[i].first == p[i + 1].first) {
            ll r = min(p[i].second, p[i + 1].second) - y0, hi = max(p[i].second, p[i + 1].second) - y0;
            if (r < hi) do { g[r][p[i].first - x0] ^= 1; ++r; } while (r < hi);
        }
        ++i;
    } while (i + 1 < ps);
    ll r = 0;
    do {
        ll c = 1;
        if (c < bw) do { g[r][c] ^= g[r][c - 1]; ++c; } while (c<bw);
        g[r].pop_back();
        ++r;
    } while (r < hh);
    ll rot = 0;
    do {
        ll ch = g.size(), cw = g[0].size();
        if (cw <= W && ch <= H) {
            vll b(cw, INF), t(cw, -1);
            ll vol = 0, c = 0;
            do {
                ll rr = 0;
                do { if (g[rr][c]) { chmin(b[c], rr); chmax(t[c], rr); } ++rr; } while (rr < ch);
                if (t[c] != -1) vol += t[c] - b[c] + 1;
                ++c;
            } while (c < cw);
            bool dup = false;
            ll os = bt[id].size(), o = 0;
            if (os > 0) do { if (bt[id][o] == b && tp[id][o] == t) dup = true; ++o; } while (o < os);
            if (!dup) { bt[id].push_back(b); tp[id].push_back(t); bh[id].push_back(ch); bv[id].push_back(vol); }
        }
        vector<vll> ng(cw, vll(ch, 0));
        ll rr = 0;
        do { ll c = 0; do { ng[cw - 1 - c][rr] = g[rr][c]; ++c; } while (c < cw); ++rr; } while (rr < ch);
        g.swap(ng);
        ++rot;
    } while (rot < 4);
}

bool fun2(ll b, string &sky) {
    ll os = bt[b].size(), o = 0;
    do {
        if (bh[b][o] <= lim) {
            ll bw = bt[b][o].size(), x = 0;
            do {
                ll y = 0, c = 0;
                do { if (bt[b][o][c] < INF && sky[x + c] > 0) chmax(y, (ll)sky[x + c] - bt[b][o][c]); ++c; } while (c < bw);
                if (y + bh[b][o] <= lim) return true;
                ++x;
            } while (x <= W-bw);
        }
        ++o;
    } while (o<os);
    return false;
}

bool fun3(ll idx, string &sky) {
    if (idx == K) return true;
    ll us = 0, c = 0;
    string key = sky;
    do {
        ll rh = lim - sky[c];
        if (rh < mch[idx]) key[c] = (char)lim;
        else us += rh;
        ++c;
    } while (c < W);
    if (us < rv[idx]) return false;
    key.push_back((char)idx);
    if (vis.count(key)) return false;
    ll j = K - 1;
    do {
        if (!fun2(j, sky)) { vis.insert(key); return false; }
        --j;
    } while (j >= idx);
    vector<vll> mv;
    ll os = bt[idx].size(), o = 0;
    do {
        if (bh[idx][o] <= lim) {
            ll bw = bt[idx][o].size(), x = 0;
            do {
                ll y = 0;
                c = 0;
                do { if (bt[idx][o][c] < INF && sky[x + c] > 0) chmax(y, (ll)sky[x + c] - bt[idx][o][c]); ++c; } while (c < bw);
                if (y + bh[idx][o] <= lim) {
                    ll ws = 0;
                    c = 0;
                    do { if (bt[idx][o][c] < INF) ws += (y + bt[idx][o][c]) - sky[x + c]; ++c; } while (c < bw);
                    mv.push_back({ws, y + bh[idx][o], o, x, y});
                }
                ++x;
            } while (x <= W - bw);
        }
        ++o;
    } while (o < os);
    stv(mv);
    ll ms = mv.size(), mi = 0;
    if (ms > 0) do {
        ll oo = mv[mi][2], x = mv[mi][3], y = mv[mi][4], bw = bt[idx][oo].size();
        string old = sky.substr(x, bw);
        c = 0;
        do { if (tp[idx][oo][c] != -1) sky[x + c] = (char)(y + tp[idx][oo][c] + 1); ++c; } while (c < bw);
        if (fun3(idx + 1, sky)) return true;
        c = 0;
        do { sky[x + c] = old[c]; ++c; } while (c < bw);
        ++mi;
    } while (mi < ms);
    vis.insert(key);
    return false;
}

// -------- Solve --------
void solve() {
    cin >> H >> W >> K;
    bt.assign(K, {}); tp.assign(K, {}); bh.assign(K, {}); bv.assign(K, {});
    ll lb = 1, i = 0;
    do {
        string s; cin >> s;
        fun1(i, s);
        if (bt[i].empty()) { prt("GAME OVER!"); return; }
        chmax(lb, *min_element(all(bh[i])));
        ++i;
    } while (i < K);
    rv.assign(K + 1, 0);
    mch.assign(K + 1, INF);
    i = K - 1;
    do {
        rv[i] = rv[i + 1] + *min_element(all(bv[i]));
        ll mh = INF, os = bt[i].size(), o = 0;
        do {
            ll c = 0, bw = bt[i][o].size();
            do { if (tp[i][o][c] != -1) chmin(mh, tp[i][o][c] - bt[i][o][c] + 1); ++c; } while (c < bw);
            ++o;
        } while (o < os);
        mch[i] = min(mch[i + 1], mh);
        --i;
    } while (i >= 0);
    chmax(lb, (rv[0] + W - 1) / W);
    ll lo = lb, hi = H, ans = -1;
    if (lo<=hi) do {
        lim = (lo + hi) >> 1;
        vis.clear();
        string sky(W, 0);
        if (fun3(0, sky)) {
            ans = lim; 
            hi = lim - 1; 
        }
        else lo = lim + 1;
    } while (lo <= hi);

    if (ans == -1) prt("GAME OVER!");
    else prt(ans);
}

int main() {
    fast_io;
    // init_combinatorics();
    solve();
    return 0;
}