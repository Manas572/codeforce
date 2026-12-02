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
    cin>>n;
    vpll vec;
    rep(i,0,n){
        ll x,y;
        cin>>x>>y;
        vec.push_back({x,y});
    }
    vll dp(n+1,INF);
    dp[0]=0;
    dp[1]=0;
    //vout(dp);
    rep(i,0,n-1){
        auto [lvl,p]=vec[i];
        if(lvl>n) continue;
        if(dp[lvl]==INF)continue;
        auto tdp=dp;
        rep(i,lvl,n){
            if(dp[i]==INF) break;
           // cout<<i<<" ";
            tdp[i+1]=min(dp[i+1],dp[i]+p);
        }
        dp=tdp;
    }
   // vout(dp);
    if(vec[n-1].first<=n && dp[vec[n-1].first]==INF) {
        prt(-1);
    }else{
       if(vec[n-1].first<=n) prt(dp[vec[n-1].first]+vec[n-1].second);
       else prt(-1);
    }
}

int main() {
    fast_io;
    // init_combinatorics();
     solve();
    return 0;
}