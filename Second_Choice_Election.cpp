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
    ll n,m;
    cin>>n>>m;
    vpll vec;
    rep(i,0,m){
        ll c1,c2;
        cin>>c1>>c2;
        vec.push_back({c1,c2});
    }
    sort(all(vec));
    vector<vpll> mat(n+1);
    vll freq(n+1,0);
    rep(i,0,m){
        if(mat[vec[i].first].empty() || mat[vec[i].first].back().first!=vec[i].second){
            mat[vec[i].first].push_back({vec[i].second,1});
        }else{
            mat[vec[i].first].back().second++;
        }
        freq[vec[i].first]++;
    }
    priority_queue<pll> pq;
    rep(i,1,n+1){
        pq.push({freq[i],-1*i});
    }
    rep(i,1,n+1){
        for(auto c:mat[i]){
            freq[c.first]+=c.second;
            pq.push({freq[c.first],-1*c.first});
        }
        ll v=freq[i];
        freq[i]=-1;
        while(!pq.empty() && pq.top().first!=freq[-pq.top().second]){
            pq.pop();
        }
        prt(pq.top().second*-1);
        freq[i]=v;
        for(auto c:mat[i]){
            freq[c.first]-=c.second;
            pq.push({freq[c.first],-1*c.first});
        }
        pq.push({freq[i],-i});
    }

}

int main() {
    fast_io;
    // init_combinatorics();
    solve();
    return 0;
}