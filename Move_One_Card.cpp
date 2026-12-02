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
bool fun(vll& a,vll& b,ll p1,ll p2,ll val,bool b1){
    ll n=a.size();
    while(p1<n && p2<n){
        if(a[p1]!=b[p2]){
            if(b1){
                if(val!=b[p2]){
                    return false;
                }else{
                    p2++;
                }
            }else{
                if(val!=a[p1]){
                    return false;
                }else{
                    p1++;
                }
            }
        }else{
            p1++;
            p2++;
        }
    }
    return true;
}
// -------- Solve --------
void solve() {
    ll n;
    cin>>n;
    vll a(n),b(n);
    vin(a,n);
    vin(b,n);
    unordered_map<ll,ll> umap1,umap2;
    rep(i,0,n){
        umap1[a[i]]++;
        umap2[b[i]]++;
    }
    for(auto x:umap1){
        if(umap2[x.first]!=x.second){
            prt("No");
            return;
        }
    }
    ll i=0;
    while(i<n && a[i]==b[i]){
        i++;
    }
    if(i==n){
        prt("Yes");
        return;
    }
    if(fun(a,b,i,i+1,b[i],false) || fun(a,b,i+1,i,a[i],true)){
        prt("Yes");
    }else{
        prt("No");
    }

}

int main() {
    fast_io;
    // init_combinatorics();
    solve();
    return 0;
}