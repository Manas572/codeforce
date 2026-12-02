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
    vector<pll> vec;
    vll deg(n,0);
    for(int i=0;i<n-1;i++){
        ll u,v;
        cin>>u>>v;
        u--;
        v--;
        deg[u]++;
        deg[v]++;
        vec.push_back({u,v});
    }
    ll node=-1;
    ll v=1;
    for(int i=0;i<n;i++){
         v=max(v,deg[i]);
        if(deg[i]>2){
            node=i;
            break;
        }
    }
    if(v<3){
        for(int i=0;i<n-1;i++){
            cout<<i<<"\n";
        }
        return;
    }
    ll v2=3;
    ll c=0;
    ll v3=0;
    rep(i,0,vec.size()){
        if(vec[i].first==node || vec[i].second==node){
            if(c<3){
                c++;
                cout<<v3<<"\n";
                v3++;
            }else{
                cout<<v2<<"\n";
                v2++;
            }
        }else{
            cout<<v2<<"\n";
            v2++;
        }
    }
}

int main() {
    fast_io;
    // init_combinatorics();
     solve();
    return 0;
}