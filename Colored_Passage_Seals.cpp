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
ll fun(ll node,ll mask,vll& prices,vector<vector<pll>>& vec,ll &n,ll& y){
    ll total=(1ll<<8);
    vll cost(total, 0);
    for (ll mask = 1; mask < total; mask++) {
        ll b = __builtin_ctzll(mask);
        cost[mask] = cost[mask ^ (1LL << b)] + prices[b];
    }
    vector<vll> vec2(total,vll(n,LLONG_MAX));
    queue<pll> q;
    q.push({0,0});
    vec2[0][0]=0;
    int lvl=0;
    while(!q.empty()){
        int s=q.size();
      for(int j=0;j<s;j++){
          auto [cn,m]=q.front();
        q.pop();
        if(cn==n-1){
           return vec2[m][cn];
        }
        for(auto x:vec[cn]){
            int nm=m|(1<<x.second);
            if(cost[nm]>y) continue;
            if(vec2[nm][x.first]!=LLONG_MAX) continue;
            vec2[nm][x.first]=lvl+1;
            q.push({x.first,nm});
        }
      }
        lvl++;
    }
    return -1;
}
// -------- Solve --------
void solve() {
    ll n,m,y;
    cin>>n>>m>>y;
    vll prices(8,0);
    vin(prices,8);
    vector<vector<pll>> vec(n);
    rep(i,0,m){
        ll u,v,c;
        cin>>u>>v>>c;
        u--;
        v--;
        c--;
        vec[u].push_back({v,c});
        vec[v].push_back({u,c});
    }
    prt(fun(n-1,0,prices,vec,n,y));
}

int main() {
    fast_io;
    // init_combinatorics();
     solve();
    return 0;
}