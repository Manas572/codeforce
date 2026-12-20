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
vll segtree;
ll query(ll idx,ll l,ll r,ll s,ll e){
    if(s>r || e<l) return 0;
    if(s<=l && r<=e) return segtree[idx];
    ll mid=l+(r-l)/2;
    return max(query(2*idx,l,mid,s,e),query(2*idx+1,mid+1,r,s,e));
}
void update(ll idx,ll l,ll r,ll pos,ll val){
    if(l==r) {
        segtree[idx]=max(val,segtree[idx]);
        return;
    }
    ll mid=l+(r-l)/2;
    if(pos<=mid) update(2*idx,l,mid,pos,val);
    else update(2*idx+1,mid+1,r,pos,val);
    segtree[idx]=max(segtree[2*idx],segtree[2*idx+1]);
}
// -------- Solve --------
void solve() {
    ll n;
    cin>>n;
    vll h(n),a(n);
    vin(h,n);
    vin(a,n);
    segtree.assign(4*n+5,0);
    rep(i,0,n){
        ll v=query(1,1,n,1,h[i]-1);
        update(1,1,n,h[i],a[i]+v);
    }
    prt(*max_element(segtree.begin(),segtree.end()));
}

int main() {
    fast_io;
    // init_combinatorics();
    solve();
    return 0;
}