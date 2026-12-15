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

ll n, pc, tid, m, qid;
vll eu, ev, pid, typ, num, dst;
vpll pts;
vector<vll> pvs, nxt;
vector<vector<double>> nxt_a;
vector<string> tnm;
vll cat, pos, mn, ent, atk, plt, sec;
vector<double> ang;
ll fun0(ll t, vll trks, vll vs) {
    ll id = pc++, mt = INF, i = 0, sz = trks.size();
    do { pid[trks[i]] = id; chmin(mt, trks[i]); ++i; } while (i < sz);
    typ.push_back(t); num.push_back(mt); pvs.push_back(vs);
    return id;
}
double fun1(ll dx, ll dy) {
    ll g = gcd(abs(dx), abs(dy));
    if (g > 0) { dx /= g; dy /= g; }
    double a = atan2(double(dx), double(dy));
    return a < 0 ? a + 2.0 * acos(-1.0) : a;
}

void fun2(vll &x1, vll &y1, vll &x2, vll &y2) {
    pts.clear();
    ll i = 1;
    do { pts.push_back({x1[i], y1[i]}); pts.push_back({x2[i], y2[i]}); ++i; } while (i <= n);
    stv(pts); pts.erase(unique(all(pts)), pts.end());
    ll vn = pts.size();
    vector<vll> ed(vn, vll(vn, 0)), vg(vn);
    eu.assign(n + 1, 0); ev.assign(n + 1, 0);
    i = 1;
    do {
        eu[i] = lower_bound(all(pts), pll{x1[i], y1[i]}) - pts.begin();
        ev[i] = lower_bound(all(pts), pll{x2[i], y2[i]}) - pts.begin();
        ed[eu[i]][ev[i]] = ed[ev[i]][eu[i]] = i;
        vg[eu[i]].push_back(ev[i]); vg[ev[i]].push_back(eu[i]);
        ++i;
    } while (i <= n);
    pid.assign(n + 1, -1); typ.clear(); num.clear(); pvs.clear();
    pc = 0; tid = -1;
    i = 1;
    do {
        ll a = eu[i], b = ev[i], j = 0, sz = vg[a].size();
        if (sz > 0) do {
            ll c = vg[a][j++];
            if (c != b && ed[b][c] && tid == -1) tid = fun0(2, {i, ed[b][c], ed[c][a]}, {a, b, c});
        } while (j < sz);
        ++i;
    } while (i <= n);
    i = 1;
    do {
        if (pid[i] == -1) {
            ll a = eu[i], b = ev[i], j = 0, s1 = vg[a].size();
            do {
                ll d = vg[a][j++];
                if (d != b && pid[ed[a][d]] == -1) {
                    ll k = 0, s2 = vg[b].size();
                    do {
                        ll c = vg[b][k++];
                        if (c != a && c != d && ed[c][d] && pid[i] == -1 && pid[ed[b][c]] == -1 && pid[ed[c][d]] == -1 && pid[ed[a][d]] == -1)
                            fun0(1, {i, ed[b][c], ed[c][d], ed[d][a]}, {a, b, c, d});
                    } while (k < s2);
                }
            } while (j < s1);
        }
        ++i;
    } while (i <= n);
    i = 1;
    do { if (pid[i] == -1) fun0(0, {i}, {eu[i], ev[i]}); ++i; } while (i <= n);
    vector<vll> atv(vn), seen(pc, vll(pc, 0)), adj(pc), ash(pc);
    i = 0;
    do { ll j = 0, sz = pvs[i].size(); do { atv[pvs[i][j++]].push_back(i); } while (j < sz); ++i; } while (i < pc);
    ll v = 0;
    do {
        ll sz = atv[v].size(), j = 0;
        if (sz > 1) do {
            ll k = j + 1;
            if (k < sz) do {
                ll p1 = atv[v][j], p2 = atv[v][k];
                if (!seen[p1][p2]) {
                    seen[p1][p2] = seen[p2][p1] = 1;
                    adj[p1].push_back(p2); ash[p1].push_back(v);
                    adj[p2].push_back(p1); ash[p2].push_back(v);
                }
                ++k;
            } while (k < sz);
            ++j;
        } while (j < sz);
        ++v;
    } while (v < vn);
    dst.assign(pc, INF); queue<ll> q;
    dst[tid] = 0; q.push(tid);
    do {
        ll u = q.front(); q.pop();
        ll sz = adj[u].size(), j = 0;
        if (sz > 0) do {
            ll w = adj[u][j++];
            if (dst[w] == INF) { dst[w] = dst[u] + 1; q.push(w); }
        } while (j < sz);
    } while (!q.empty());
    nxt.assign(pc, {}); nxt_a.assign(pc, {});
    ll u = 0;
    do {
        if (u != tid && dst[u] != INF) {
            vector<tuple<double, ll, ll, double>> cand;
            ll sz = adj[u].size(), j = 0;
            if (sz > 0) do {
                ll w = adj[u][j], sh = ash[u][j];
                if (dst[w] == dst[u] - 1) {
                    ll dx = 0, dy = 1;
                    if (typ[w] == 0) {
                        ll o = eu[num[w]] ^ ev[num[w]] ^ sh;
                        dx = pts[o].first - pts[sh].first; dy = pts[o].second - pts[sh].second;
                    } else if (typ[u] == 0) {
                        ll o = eu[num[u]] ^ ev[num[u]] ^ sh;
                        dx = pts[sh].first - pts[o].first; dy = pts[sh].second - pts[o].second;
                    } else {
                        ll sx1 = 0, sy1 = 0, sx2 = 0, sy2 = 0, l = 0, s1 = pvs[u].size(), s2 = pvs[w].size();
                        do { sx1 += pts[pvs[u][l]].first; sy1 += pts[pvs[u][l]].second; ++l; } while (l < s1);
                        l = 0; do { sx2 += pts[pvs[w][l]].first; sy2 += pts[pvs[w][l]].second; ++l; } while (l < s2);
                        dx = sx2 * s1 - sx1 * s2; dy = sy2 * s1 - sy1 * s2;
                    }
                    double aa = 0;
                    if (typ[u] == 0) {
                        ll o = eu[num[u]] ^ ev[num[u]] ^ sh;
                        aa = fun1(pts[o].first - pts[sh].first, pts[o].second - pts[sh].second);
                    }
                    cand.push_back({fun1(dx, dy), num[w], w, aa});
                }
                ++j;
            } while (j < sz);
            stv(cand);
            ll cs = cand.size(), k = 0;
            if (cs > 0) do {
                auto [a0, n0, w, aa] = cand[k++];
                nxt[u].push_back(w);
                nxt_a[u].push_back(aa);
            } while (k < cs);
        }
        ++u;
    } while (u < pc);
}

void fun3(ll c, string &ln) {
    string s;
    ll i = 0, ll_ = ln.size();
    if (ll_ > 0) do { if (!isspace((unsigned char)ln[i])) s.push_back(ln[i]); ++i; } while (i < ll_);
    if (s.empty() || s == "NULL") return;
    ll sl = s.size(); i = 0;
    do {
        string nm; do { nm.push_back(s[i++]); } while (i < sl && isalpha((unsigned char)s[i]));
        ll tk = 0; do { tk = tk * 10 + (s[i++] - '0'); } while (i < sl && isdigit((unsigned char)s[i]));
        ll p = pid[tk];
        tnm.push_back(nm); cat.push_back(c); pos.push_back(p); mn.push_back(dst[p]);
        ang.push_back(fun1(pts[eu[tk]].first - pts[ev[tk]].first, pts[eu[tk]].second - pts[ev[tk]].second));
        ent.push_back(0); atk.push_back(tk); plt.push_back(0); sec.push_back(0);
    } while (i < sl);
}
void fun4() {
    vll occ(pc, 0), st, act;
    ll pl = 0, i = 0;
    if (m > 0) do {
        occ[pos[i]]++;
        if (pos[i] == tid) st.push_back(i);
        else if (dst[pos[i]] != INF) act.push_back(i);
        ++i;
    } while (i < m);
    if (!st.empty()) {
        sort(all(st), [&](ll a, ll b) { return pll{cat[a], atk[a]} < pll{cat[b], atk[b]}; });
        ll sz = st.size(); i = 0;
        do { plt[st[i]] = ++pl; sec[st[i]] = 0; ++i; } while (i < sz);
    }
    ll sc = 0;
    if (pos[qid] != tid) do {
        ++sc;
        vll mv(m, 0), rl(pc, 0);
        bool tin = false, prog;
        ll asz = act.size();
        do {
            prog = false;
            vll jb(pc, -1);
            vector<tuple<ll, ll, double, ll>> jk(pc, {INF, INF, 1e9, INF});
            if (asz > 0) { i = 0; do {
                ll tr = act[i++], u = pos[tr];
                if (!mv[tr] && u != tid && !rl[u] && typ[u] == 1) {
                    tuple ck{cat[tr], ent[tr], ang[tr], atk[tr]};
                    if (jb[u] == -1 || ck < jk[u]) { jb[u] = tr; jk[u] = ck; }
                }
            } while (i < asz); }
            ll btr = -1, bnxt = -1, btk = INF; double ba = 1e9;
            tuple<ll, double, ll> gk = {INF, 1e9, INF};
            if (asz > 0) { i = 0; do {
                ll tr = act[i++], u = pos[tr];
                if (!mv[tr] && u != tid && !rl[u] && (typ[u] != 1 || jb[u] == tr)) {
                    ll j = 0, ns = nxt[u].size(), pick = -1;
                    double ca = 0;
                    if (ns > 0) do {
                        ll v = nxt[u][j];
                        bool fl = (typ[v] == 2 ? tin : occ[v] >= (typ[v] == 1 ? 2 : 1));
                        if (!fl) { pick = v; ca = (typ[u] == 1 ? ang[tr] : nxt_a[u][j]); break; }
                        ++j;
                    } while (j < ns);
                    if (pick != -1) {
                        ll ctk = (typ[u] == 1 ? atk[tr] : num[u]);
                        tuple ck{cat[tr], ca, ctk};
                        if (btr == -1 || ck < gk) { btr = tr; bnxt = pick; ba = ca; btk = ctk; gk = ck; }
                    }
                }
            } while (i < asz); }
            if (btr != -1) {
                ll u = pos[btr];
                occ[u]--; rl[u] = 1; mv[btr] = 1;
                pos[btr] = bnxt; occ[bnxt]++;
                if (typ[bnxt] == 1) { ent[btr] = sc; ang[btr] = ba; atk[btr] = btk; }
                else if (typ[bnxt] == 2) { tin = true; plt[btr] = ++pl; sec[btr] = sc; }
                prog = true;
            }
        } while (prog);
    } while (pos[qid] != tid);
}

// -------- Solve --------
void solve() {
    cin>>n;
    vll x1(n + 1), y1(n + 1), x2(n + 1), y2(n + 1);
    ll i = 1;
    do { cin >> x1[i] >> y1[i] >> x2[i] >> y2[i]; ++i; } while (i<=n);
    fun2(x1, y1, x2, y2);
    string ln; getline(cin, ln);
    tnm.clear(); cat.clear(); pos.clear(); mn.clear();
    ang.clear(); ent.clear(); atk.clear(); plt.clear(); sec.clear();
    ll c=0;
    do {getline(cin, ln); fun3(c++,ln); } while (c<3);
    string qn; cin>>qn;
    m=tnm.size();
    qid = -1;
    if (m > 0) { i = 0; do { if (tnm[i] == qn) qid = i; ++i; } while (i < m); }
    if (qid == -1 || mn[qid] == INF) { prt(-1); return; }
    fun4();
    cout << plt[qid] << "P-" << (sec[qid] - mn[qid]) << "sec\n";
}

int main() {
    fast_io;
    // init_combinatorics();
    solve();
    return 0;
}