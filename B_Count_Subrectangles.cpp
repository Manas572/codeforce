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

void fun(vpll& fac,ll k){
    for(int i=1;i*i<=k;i++){
        if((k%i)!=0) continue;
        ll v=k/i;
        fac.push_back({i,v});
    }
}
// -------- Solve --------
void solve() {
    ll n,m,k;
    cin>>n>>m>>k;
    vll a(n);
    vll b(m);
    vin(a,n);
    vin(b,m);
    vll va(n+1,0);
    vll vb(m+1,0);
    ll c=0;
    rep(i,0,n){
        if(a[i]==1){
            c+=1;
            va[c]++;
        }else{
            c=0;
        }
    }
    c=0;
    rep(i,0,m){
        if(b[i]==1){
            c+=1;
            vb[c]++;
        }else{
            c=0;
        }
    }
   // vb[c]++;
    rev(i,n-1,0){
        va[i]+=va[i+1];
    }
    rev(i,m-1,0){
        vb[i]+=vb[i+1];
    }
    // vout(va);
    // vout(vb);
    vpll fac;
    fun(fac,k);
    //prt(fac.size());
    ll ans=0;
    rep(i,0,fac.size()){
        if(fac[i].first<=n && fac[i].second<=m) {
        ans+=va[fac[i].first]*vb[fac[i].second];
        }
        if(fac[i].first!=fac[i].second){
            if(fac[i].first>m) continue;
            if(fac[i].second>n) continue;
            ans+=vb[fac[i].first]*va[fac[i].second];
        }
    }
    prt(ans);
}

int main() {
    fast_io;
    // init_combinatorics();
     solve();
    return 0;
}