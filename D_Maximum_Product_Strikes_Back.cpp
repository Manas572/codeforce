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

// -------- Solve --------
void solve() {
    ll n;
    cin >> n;
    vll vec(n);
    vin(vec, n);
    vll vec2;
    vec2.push_back(-1); 
    rep(k, 0, n) {
        if (vec[k] == 0) {
            vec2.push_back(k);
        }
    }
    vec2.push_back(n); 
    priority_queue<vll> ans;
    ans.push({0, 0, n});
    rep(z, 0, (ll)vec2.size() - 1) {
        ll i = vec2[z];
        ll j = vec2[z+1];
        ll v = 0,s=0;
        rep(k, i + 1, j) {
            if(abs(vec[k])==2)v++;
            if(vec[k]<0) s++;
        }
        if(!(s&1))ans.push({v, i+1, n-j});
        ll l = -1, m = -1;
        rep(k, i+1, j) {
            if (vec[k] < 0) {
                if (l == -1) l = k;
                m = k;
            }
        }

        if (l != -1) {
            v=0,s=0;
            rep(k, i + 1, l) {
              if(abs(vec[k])==2)v++;
            if(vec[k]<0) s++;
            }
             if(!(s&1))ans.push({v, i + 1, n - l});
            v=0,s=0;
            rep(k, l + 1, j) {
               if(abs(vec[k])==2)v++;
            if(vec[k]<0) s++;
            }
             if(!(s&1))ans.push({v, l + 1, n - j});
            v=0,s=0;
            rep(k, i + 1, m) {
               if(abs(vec[k])==2)v++;
            if(vec[k]<0) s++;
            }
             if(!(s&1))ans.push({v, i + 1, n - m});
            v=0,s=0;
            rep(k, m + 1, j) {
               if(abs(vec[k])==2)v++;
            if(vec[k]<0) s++;
            }
             if(!(s&1)) ans.push({v, m + 1, n - j});
        }
    }

    auto p = ans.top();
    cout << p[1] << " " << p[2] << "\n";
}

int main() {
    fast_io;
    // init_combinatorics();
    tc solve();
    return 0;
}