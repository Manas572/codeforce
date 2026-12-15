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

vector<vll> g;
vll to, cp, lvl, it;
void fun1(ll u, ll v, ll c) {
    g[u].push_back((ll)to.size());
    to.push_back(v);
    cp.push_back(c);
    g[v].push_back((ll)to.size());
    to.push_back(u);
    cp.push_back(0);
}

bool fun2(ll s, ll t) {
    fill(all(lvl), -1);
    queue<ll> q;
    lvl[s] = 0;
    q.push(s);
    do {
        ll u = q.front();
        q.pop();
        ll sz = (ll)g[u].size();
        if (sz > 0) {
            ll i = 0;
            do {
                ll id = g[u][i];
                ll v = to[id];
                if (cp[id] > 0 && lvl[v] == -1) {
                    lvl[v] = lvl[u] + 1;
                    q.push(v);
                }
                ++i;
            } while (i < sz);
        }
    } while (!q.empty());

    return lvl[t]!=-1;
}

ll fun3(ll u, ll t, ll f) {
    if (u == t || f == 0) return f;
    ll sz = (ll)g[u].size();
    if (it[u] < sz) {
        do {
            ll id = g[u][it[u]];
            ll v = to[id];
            if (cp[id] > 0 && lvl[v] == lvl[u] + 1) {
                ll tr = fun3(v, t, min(f, cp[id]));
                if (tr > 0) {
                    cp[id] -= tr;
                    cp[id ^ 1] += tr;
                    return tr;
                }
            }
            ++it[u];
        } while (it[u] < sz);
    }
    return 0;
}

ll fun4(ll s, ll t) {
    ll fl = 0;
    if (fun2(s, t)) {
        do {
            fill(all(it), 0);
            ll p;
            do {
                p = fun3(s, t, INF);
                fl += p;
            } while (p > 0);
        } while (fun2(s, t));
    }
    return fl;
}

// -------- Solve --------
void solve() {
    ll n, m, sc, dc;
    cin >> n >> m >> sc >> dc;
    vll pop(n);
    ll i = 0;
    do {
        cin>>pop[i];
        ++i;
    } while (i<n);
    vll ru(m), rv(m), rc(m), rt(m), rk(m);
    if (m > 0) {
        i=0;
        do {
            cin >> ru[i] >> rv[i] >> rc[i] >> rt[i] >> rk[i];
            --ru[i];
            --rv[i];
            ++i;
        } while (i < m);
    }
    vll ec(n, 0);
    if (dc > 0) {
        i = 0;
        do {
            ll z, cap;
            cin >> z >> cap;
            ec[z - 1] += cap;
            ++i;
        } while (i < dc);
    }
    ll h;
    cin >> h;
    ll tot = n * (h + 1) + 2;
    ll s = tot - 2, t = tot - 1;
    g.assign(tot, vll());
    to.clear();
    cp.clear();
    lvl.resize(tot);
    it.resize(tot);
    i = 0;
    do {
        if (pop[i] > 0) {
            fun1(s, i * (h + 1), pop[i]);
        }
        if (h > 0) {
            ll tm = 0;
            do {
                fun1(i * (h + 1) + tm, i * (h + 1) + tm + 1, INF);
                ++tm;
            } while (tm < h);
        }
        if (ec[i] > 0) {
            fun1(i * (h + 1) + h, t, ec[i]);
        }
        ++i;
    } while (i<n);
    if (m>0) {
        i=0;
        do {
            ll lim = min(rk[i] - 1, h - rt[i]);
            if (lim >= 0) {
                ll tm = 0;
                do {
                    fun1(ru[i] * (h + 1) + tm, rv[i] * (h + 1) + tm + rt[i], rc[i]);
                    ++tm;
                } while (tm <= lim);
            }
            ++i;
        } while (i < m);
    }
    prt(fun4(s, t));
}

int main() {
    fast_io;
    // init_combinatorics();
    solve();
    return 0;
}