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
bool fun(ll m, vpll& vec2, vll vec) {
    ll ind = upper_bound(vec2.begin(), vec2.end(),pll{m,LLONG_MAX})-vec2.begin();
    ll val = vec2.size()-ind;
    if(val == 0) return true;
    if(val > 2) return false;
    if(val==2) {
        ll l = vec2[ind].second;
        ll r = vec2[ind+1].second;
        if(l > r) swap(l,r);
        rep(i,l,r) {
            vec[i] *= 2;
        }
        reverse(vec.begin()+l, vec.begin()+r);
        rep(i,1,vec.size()) {
            if(abs(vec[i]-vec[i-1]) > m)
                return false;
        }
        return true;
    }

    ll x = vec2[ind].second-1;
    ll n = vec.size();
    rev(i,x,0) {
        if(i < x && 2LL*abs(vec[i]-vec[i+1]) > m)break;
        if(abs(2LL*vec[i]-vec[x+1]) <= m &&(i == 0 || abs(2LL*vec[x]-vec[i-1]) <= m)) {
            return true;
        }
    }

    rep(j,x+1,n) {
        if(j > x+1 && 2LL*abs(vec[j]-vec[j-1]) > m)break;
        if(abs(vec[x]-2LL*vec[j]) <= m &&(j == n-1 || abs(2LL*vec[x+1]-vec[j+1]) <= m)) {
            return true;
        }
    }

    return false;
}
// -------- Solve --------
void solve() {
    ll n;
    cin>>n;
    vll vec(n);
    vin(vec,n);
    vpll vec2;
    rep(i,1,n){
        vec2.push_back({abs(vec[i]-vec[i-1]),i});
    }
    sort(all(vec2));
    ll r=vec2[vec2.size()-1].first;
    ll l=0;
    ll ans=-1;
    while(l<=r){
        ll m=l+(r-l)/2;
        if(fun(m,vec2,vec)){
            ans=m;
            r=m-1;
        }else{
            l=m+1;
        }
    }
    prt(ans);
}

int main() {
    fast_io;
    // init_combinatorics();
    tc solve();
    return 0;
}