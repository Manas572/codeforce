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
bool pos(vll& vec,vll& dp){
    ll n=dp.size();
    for(int i=0;i<vec.size();i++){
        for(int j=n-1;j>=vec[i];j--){
            if(((j-vec[i])>=0)&&dp[j-vec[i]]==1){
                dp[j]=1;
            }
        }
    }
    return dp[n-1];
}

// -------- Solve --------
void solve() {
    ll n;
    cin>>n;
    vll vec(n);
    vin(vec,n);
    ll s=accumulate(all(vec),0ll);
    if(s&1){
        prt(0);
        return;
    }
    vll dp((s/2)+1,0);
    dp[0]=1;
    if(!pos(vec,dp)){
        prt(0);
        return;
    }
    for(int i=0;i<n;i++){
        if(vec[i]&1){
            prt(1);
            prt(i+1);
            return;
        }
    }
    ll b= LLONG_MAX;
    ll ans=-1;
    for(int i=0;i<n;i++){
        ll v=__builtin_ctzll(vec[i]);
        if(b>v){
            b=v;
            ans=i+1;
        }
    }
    prt(1);
    prt(ans);
}

int main() {
    fast_io;
    // init_combinatorics();
     solve();
    return 0;
}