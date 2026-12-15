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

ll n, m, cap, k;
vector<string> g;
vll dx = {-1, 1, 0, 0};
vll dy = {0, 0, -1, 1};
ll fun1(ll r, ll c, ll ox, ll mk) {
    return (((r * m + c) * (cap + 1) + ox) << k) | mk;
}
ll fun2(ll sr, ll sc) {
    ll tot = n * m * (cap + 1) * (1LL << k);
    vll d(tot, INF);
    priority_queue<vll, vector<vll>, greater<vll>> pq;
    ll st = fun1(sr, sc, cap, 0);
    d[st] = 0;
    pq.push({0, sr, sc, cap, 0});
    if (!pq.empty()) {
        do {
            vll cur = pq.top();
            pq.pop();
            ll dist = cur[0], r = cur[1], c = cur[2], ox = cur[3], mk = cur[4];
            ll id = fun1(r, c, ox, mk);
            if (dist != d[id]) continue;
            if (g[r][c] == 'X') return dist;
            ll dir = 0;
            do {
                ll nr = r + dx[dir];
                ll nc = c + dy[dir];
                ++dir;
                if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
                char ch = g[nr][nc];
                if (ch == '#') continue;
                ll nox = ox, nmk = mk, w = 1;
                if (ch == 'M') {
                    w = 3;
                } else if (ch == 'F') {
                    if (ox < 1) continue;
                    w = 2;
                    nox = ox - 1;
                } else if (ch == 'O') {
                    nox = cap;
                } else if (ch >= 'a' && ch < 'a' + k) {
                    nmk |= (1LL << (ch - 'a'));
                } else if (ch >= 'A' && ch < 'A' + k) {
                    if (!((mk >> (ch - 'A')) & 1LL)) continue;
                }
                ll nid = fun1(nr, nc, nox, nmk);
                if (dist + w < d[nid]) {
                    d[nid] = dist + w;
                    pq.push({d[nid], nr, nc, nox, nmk});
                }
            } while (dir < 4);
        } while (!pq.empty());
    }
    return -1;
}

// -------- Solve --------
void solve() {
    cin>>n>>m>>cap>>k;
    g.resize(n);
    ll sr = -1, sc = -1;
    ll i = 0;
    do {
        cin >> g[i];
        ll j = 0;
        do {
            if (g[i][j] == 'S') {
                sr = i;
                sc = j;
            }
            ++j;
        } while (j < m);
        ++i;
    } while (i < n);
    prt(fun2(sr, sc));
}

int main() {
    fast_io;
    solve();
    return 0;
}