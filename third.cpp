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

ll n, m, b, k, r, c, kc;
vector<vll> to, wt, rq, col;
vll wid, rf;
vector<vector<vll>> dp;

void fun1(ll mk) {
    priority_queue<pll, vpll, greater<pll>> pq;
    ll u = 0;
    do {
        ll ox = 0;
        do {
            if (dp[mk][u][ox] < INF) {
                pq.push({dp[mk][u][ox], u * (b + 1) + ox});
            }
            ++ox;
        } while (ox <= b);
        ++u;
    } while (u < n);
    if (!pq.empty()) {
        do {
            pll cur = pq.top();
            pq.pop();
            ll d = cur.first;
            u = cur.second / (b + 1);
            ll ox = cur.second % (b + 1);
            if (d != dp[mk][u][ox]) continue;
            ll sz = (ll)to[u].size();
            if (sz > 0) {
                ll i = 0;
                do {
                    ll v = to[u][i], w = wt[u][i], need = rq[u][i];
                    ++i;
                    if (ox < need) continue;
                    ll ci = col[u][v], nmk = mk;
                    if (ci != -1) {
                        if (mk & (1LL << (k + ci))) continue;
                        nmk |= (1LL << (k + ci));
                    }
                    if (wid[v] != -1) {
                        nmk |= (1LL << wid[v]);
                    }
                    if (nmk != mk) continue;
                    ll nx = ox - need;
                    if (rf[v]) nx = b;
                    if (d + w < dp[mk][v][nx]) {
                        dp[mk][v][nx] = d + w;
                        pq.push({dp[mk][v][nx], v * (b + 1) + nx});
                    }
                } while (i < sz);
            }
        } while (!pq.empty());
    }
}

void fun2(ll mk) {
    ll u = 0;
    do {
        ll ox = 0;
        do {
            ll d = dp[mk][u][ox];
            if (d < INF) {
                ll sz = (ll)to[u].size();
                if (sz > 0) {
                    ll i = 0;
                    do {
                        ll v = to[u][i], w = wt[u][i], need = rq[u][i];
                        ++i;
                        if (ox < need) continue;
                        ll ci = col[u][v], nmk = mk;
                        if (ci != -1) {
                            if (mk & (1LL << (k + ci))) continue;
                            nmk |= (1LL << (k + ci));
                        }
                        if (wid[v] != -1) {
                            nmk |= (1LL << wid[v]);
                        }
                        if (nmk == mk) continue;
                        ll nx = ox - need;
                        if (rf[v]) nx = b;
                        chmin(dp[nmk][v][nx], d + w);
                    } while (i < sz);
                }
            }
            ++ox;
        } while (ox <= b);
        ++u;
    } while (u < n);
}

// -------- Solve --------
void solve() {
    cin >> n >> m >> b >> k;
    to.assign(n, vll());
    wt.assign(n, vll());
    rq.assign(n, vll());
    col.assign(n, vll(n, -1));
    wid.assign(n, -1);
    rf.assign(n, 0);
    ll i=0;
    if (m>0) {
        do {
            ll u, v, t, ox;
            cin >> u >> v >> t >> ox;
            --u; --v;
            to[u].push_back(v);
            wt[u].push_back(t);
            rq[u].push_back(ox);
            to[v].push_back(u);
            wt[v].push_back(t);
            rq[v].push_back(ox);
            ++i;
        } while (i<m);
    }
    i = 0;
    if (k>0) {
        do {
            ll w;
            cin >> w;
            wid[w - 1] = i;
            ++i;
        } while (i < k);
    }
    cin >> r;
    i = 0;
    if (r>0) {
        do {
            ll x;
            cin >> x;
            rf[x - 1] = 1;
            ++i;
        } while (i < r);
    }
    cin >> c;
    i = 0;
    if (c > 0) {
        do {
            ll u, v;
            cin >> u >> v;
            --u; --v;
            col[u][v] = i;
            col[v][u] = i;
            ++i;
        } while (i < c);
    }
    ll s,dst;
    cin >> s >> dst;
    --s; --dst;
    kc = k + c;
    ll lim = (1LL << kc);
    dp.assign(lim, vector<vll>(n, vll(b + 1, INF)));
    ll st = 0;
    if (wid[s]!=-1) st |= (1LL<<wid[s]);
    dp[st][s][b] = 0;
    ll mk = st;
    do {
        fun1(mk);
        fun2(mk);
        ++mk;
    } while (mk<lim);
    ll fw = (1LL << k) - 1, ans = INF;
    mk = 0;
    do {
        if ((mk&fw) == fw) {
            ll ox = 0;
            do {
                chmin(ans, dp[mk][dst][ox]);
                ++ox;
            } while (ox <= b);
        }
        ++mk;
    } while (mk < lim);

    if (ans >= INF) prt(-1);
    else prt(ans);
}

int main() {
    fast_io;
    // init_combinatorics();
    solve();
    return 0;
}