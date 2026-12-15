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

ll lg;
vector<vll> par;
vll v1, v2, v3;
string s1, s2;
ll cnt1 = 0, cnt2 = 0;

ll fun1(ll pos, char c, ll p) {
    ll node=cnt1++;
    v1[node]=pos;
    s1[node]=c;
    par[node][0]=p;
    ll j=1;
    if (j<lg) {
        do {
            if (par[node][j-1]!=-1) {
                par[node][j]=par[par[node][j-1]][j-1];
            } else {
                par[node][j]=-1;
            }
            ++j;
        } while (j < lg);
    }
    return node;
}

ll fun2(ll node,ll k) {
    if (k>=(1LL<<lg)) return -1;
    ll j=0;
    if (node!=-1 && j<lg) {
        do {
            if ((k >> j) & 1LL) {
                node = par[node][j];
            }
            ++j;
        } while (node != -1 && j < lg);
    }
    return node;
}

ll fun3(ll pos, char c, ll p) {
    ll node = cnt2++;
    v2[node] = pos;
    s2[node] = c;
    v3[node] = p;
    return node;
}

// -------- Solve --------
void solve() {
    ll n;
    cin>>n;
    if(n==0) {
        prt("");
        return;
    }
    vll vec8;
    lg=(ll)log2(n)+1;
    par.assign(n, vll(lg, -1));
    v1.assign(n,-1);
    v2.assign(n,-1);
    v3.assign(n,-1);
    s1.assign(n,'\0');
    s2.assign(n,'\0');
    cnt1 = 0;
    cnt2 = 0;
    ll cur = 0;
    ll h1 = -1, h2 = -1;
    vpll segs;
    vector<array<ll, 3>> hist;
    hist.reserve(n);
    ll rem = n;
    do {
        string cmd;
        cin >> cmd;
        if (cmd == "PRINT") {
            char c;
            cin >> c;
            if (c >= 'a' && c <= 'z') {
                hist.push_back({h1, h2, 0});
                h1 = fun1(++cur, c, h1);
            } else if (c >= 'A' && c <= 'Z') {
                hist.push_back({h1, h2, 0});
                if (h1 != -1) {
                    h1 = par[h1][0];
                }
                h1 = fun1(++cur, c, h1);
            } else if (c=='#') {
                hist.push_back({h1, h2, 1});
                segs.push_back({h1, h2});
                h1 = -1;
                h2 = -1;
            } else if (c == '~') {
                if (h1 != -1) {
                    hist.push_back({h1, h2, 0});
                    h1 = par[h1][0];
                }
            }
        } else if (cmd=="BACKSPACE") {
            if (h1 != -1) {
                hist.push_back({h1, h2, 0});
                h1 = par[h1][0];
            }
        } else if (cmd == "LOCK") {
            if (h1 != -1 || h2 != -1) {
                hist.push_back({h1, h2, 0});
                ll x1 = (h1 != -1 ? v1[h1] : -1);
                ll x2 = (h2 != -1 ? v2[h2] : -1);
                if (x1 > x2) {
                    char c = s1[h1];
                    ll pos = v1[h1];
                    h1 = par[h1][0];
                    h2 = fun3(pos, c, h2);
                } else {
                    char c=s2[h2];
                    ll pos=v2[h2];
                    h2=v3[h2];
                    h1 = fun1(pos, c, h1);
                }
            }
        } else if (cmd == "ERASE") {
            ll k;
            cin >> k;
            if (h1 != -1) {
                hist.push_back({h1, h2, 0});
                h1 = fun2(h1, k);
            }
        } else if (cmd == "UNDO") {
            if (!hist.empty()) {
                auto h = hist.back();
                hist.pop_back();
                if (h[2] == 1) {
                    segs.pop_back();
                }
                h1 = h[0];
                h2 = h[1];
            }
        }
    } while (--rem > 0);
    segs.push_back({h1, h2});
    string ans;
    ll idx = 0, sz = (ll)segs.size();
    do {
        ll a = segs[idx].first;
        ll b = segs[idx].second;
        vector<pair<ll, char>> l1, l2;
        if (a != -1) {
            do {
                l1.push_back({v1[a], s1[a]});
                a = par[a][0];
            } while (a != -1);
            reverse(all(l1));
        }
        if (b != -1) {
            do {
                l2.push_back({v2[b], s2[b]});
                b = v3[b];
            } while (b != -1);
            reverse(all(l2));
        }
        ll i = 0, j = 0;
        ll n1 = (ll)l1.size(), n2 = (ll)l2.size();
        if (i < n1 && j < n2) {
            do {
                if (l1[i].first < l2[j].first) {
                    ans.push_back(l1[i++].second);
                } else {
                    ans.push_back(l2[j++].second);
                }
            } while (i < n1 && j < n2);
        }
        if (i < n1) {
            do {
                ans.push_back(l1[i++].second);
            } while (i < n1);
        }
        if (j < n2) {
            do {
                ans.push_back(l2[j++].second);
            } while (j < n2);
        }
        ++idx;
    } while (idx < sz);
    prt(ans);
}

int main() {
    fast_io;
    solve();
    return 0;
}