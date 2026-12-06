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
vector<string> fun(vector<string>vec2,ll lvl){
    if(lvl==0) return {""};
    if(lvl==1) return vec2;
    auto vec3=fun(vec2,lvl-1);
    vector<string> ans;
    rep(i,0,vec2.size()){
        rep(j,0,vec3.size()){
          if (vec2[i][0] > vec3[j].back()) {
                ans.push_back(vec3[j] + vec2[i]);
            }
        }
    }
    return ans;
}
// -------- Solve --------
void solve() {
    ll n,k;
    cin>>n>>k;
    string s;
    cin>>s;
    string s2;
    cin>>s2;
    vll freq(26,0);
    rep(i,0,n){
        freq[s[i]-'a']++;
    }
    vector<string> vec2;
    rep(i,0,26){
      if (freq[i] > 0) {
    vec2.push_back(std::string(1, static_cast<char>(i + 'a')));
    }
    }
    ll u=min((ll) vec2.size(),k);
    auto ans=fun(vec2,u);
   vector<vector<ll>> freqans(ans.size(),vector<ll>(26,0));
   rep(i,0,ans.size()){
    rep(j,0,u){
        freqans[i][ans[i][j]-'a']++;
    }
   }
   ll ans1=0;
   rep(i,0,ans.size()){
    ll temp=0;
    ll cnt=0;
    rep(j,0,n){
        if(s[j]!=s2[j]){
           if(freqans[i][s[j]-'a']){
            cnt++;
           }else{
             temp+=(cnt*(cnt+1))/2;
            cnt=0;
           }
        }else{
            cnt++;
        }
    }
    temp+=(cnt*(cnt+1))/2;
    ans1=max(ans1,temp);
   }
   prt(ans1);
}

int main() {
    fast_io;
    // init_combinatorics();
    tc solve();
    return 0;
}