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

ll fun(ll node,ll color,ll par,unordered_map<ll,vll>& umap,vector<vll>& dp){
    if(dp[node][color]!=-1) return dp[node][color];
    ll ans=1;
    if(color==0){
        ll v1=0,v2=0;
        for(auto x:umap[node]){
            if(x==par)continue;
            v1=(fun(x,0,node,umap,dp))%MOD;
            v2=(fun(x,1,node,umap,dp))%MOD;
            ans=(ans*(v1+v2))%MOD;
        }
    }else if(color==1){
          for(auto x:umap[node]){
            if(x==par) continue;
            ans=(ans*fun(x,0,node,umap,dp))%MOD;
        }
    }
    dp[node][color]=ans;
    return ans;
}
// -------- Solve --------
void solve() {
    ll n;
    cin>>n;
    unordered_map<ll,vll> umap;
    rep(i,0,n-1){
        ll x,y;
        cin>>x>>y;
        umap[x].push_back(y);
        umap[y].push_back(x);
    }
    ll ans=0;
    vector<vll> dp(n+1,vector<ll>(2,-1));
    ans=(ans+fun(1,0,-1,umap,dp))%MOD;
    ans=(ans+fun(1,1,-1,umap,dp))%MOD;
    prt(ans);
}

int main() {
    fast_io;
    // init_combinatorics();
    solve();
    return 0;
}