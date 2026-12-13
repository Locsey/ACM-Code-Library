#include <bits/stdc++.h>

using std::cin;
using std::cout;
using std::vector;

#define pb push_back
#define fi first
#define se second
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
#define mem(a, b) memset(a, b, sizeof(a))

typedef long long ll;
typedef unsigned long long ull;
typedef double db;
typedef std::pair<ll, ll> pii;
typedef vector<int> vi;
typedef vector<ll> vll;

// ---------- Debug Overloads (C++98) ----------
template <typename T>
std::ostream& operator<<(std::ostream& os, const std::vector<T>& v) {
    os << "[";
    for (size_t i = 0; i < v.size(); ++i) os << (i ? ", " : "") << v[i];
    return os << "]";
}
template <typename T1, typename T2>
std::ostream& operator<<(std::ostream& os, const std::pair<T1, T2>& p) {
    return os << "(" << p.first << ", " << p.second << ")";
}
template <typename T>
std::ostream& operator<<(std::ostream& os, const std::set<T>& s) {
    os << "{";
    typename std::set<T>::const_iterator it = s.begin();
    while (it != s.end()) {
        os << *it;
        ++it;
        if (it != s.end()) os << ", ";
    }
    return os << "}";
}

// ---------- Debug Macros ----------
#ifdef LOCAL_DEBUG
#define debug(x) std::cerr << #x << " = " << x << '\n'
#define debug2(x, y) std::cerr << #x << " = " << x << ", " << #y << " = " << y << '\n'
#define debug3(x, y, z) std::cerr << #x << " = " << x << ", " << #y << " = " << y << ", " << #z << " = " << z << '\n'
#define debug_arr(arr, n) { std::cerr << #arr << " = ["; \
    for (int _i = 0; _i < (n); ++_i) std::cerr << (arr)[_i] << (_i == (n) - 1 ? "" : ", "); \
    std::cerr << "]\n"; }
#define debug_mat(mat, n, m) { std::cerr << #mat << ":\n"; \
    for (int _i = 0; _i < (n); ++_i) { \
        std::cerr << "  ["; \
        for (int _j = 0; _j < (m); ++_j) std::cerr << (mat)[_i][_j] << (_j == (m) - 1 ? "" : ", "); \
        std::cerr << "]\n"; \
    } }
#else
#define debug(x)
#define debug2(x, y)
#define debug3(x, y, z)
#define debug_arr(arr, n)
#define debug_mat(mat, n, m)
#endif

// ---------- Fast IO ----------
inline int read() {
    int f = 1, s = 0; 
    char ch = getchar();
    while (!isdigit(ch)) { 
        if (ch == '-') f = -f; 
        ch = getchar(); 
    }
    while (isdigit(ch)) { 
        s = (s << 1) + (s << 3) + (ch ^ 48); 
        ch = getchar(); 
    }
    return f * s;
}

// ---------- Fast Power ----------
inline ll qpow(ll a, ll b, ll p) {
    ll s = 1;
    for (ll bas = a; b; b >>= 1, bas = bas * bas % p)
        if (b & 1) s = s * bas % p;
    return s;
}

const int M = 1e5 + 5;
const int INF = 0x3f3f3f3f;
const int mod = 998244353;
const ll INFLL = (ll)(1e18) + 1; 
const db eps = 1e-8;

namespace Solver {
    int n, q;
    pii a[M]; 
    struct nd {
        int l, r, tg; 
        int mn; 
    } t[M << 2]; 

    inline void pus(int p) {t[p].mn = std :: min(t[p << 1].mn, t[p << 1 | 1].mn); }
    inline void byd(int p, int l, int r) {
        t[p].l = l, t[p].r = r; 
        if(l == r) return t[p].mn = l, void(); 
        int mid = l + r >> 1; 
        byd(p << 1, l, mid), byd(p << 1 | 1, mid + 1, r); 
        pus(p); 
    }
    inline void push_down_tg(int p, int v) {t[p].mn += v, t[p].tg += v; }
    inline void pusd(int p) {if(t[p].tg) push_down_tg(p << 1, t[p].tg), push_down_tg(p << 1 | 1, t[p].tg), t[p].tg = 0; }
    inline void upd(int p, int l, int r, int v) {
        if(l <= t[p].l && t[p].r <= r) return push_down_tg(p, v), void();
        int mid = t[p].l + t[p].r >> 1; pusd(p); 
        if(l <= mid) upd(p << 1, l, r, v); if(r > mid) upd(p << 1 | 1, l, r, v); pus(p); 
    }
    int mnp; 
    inline void Q2(int p) {
        if(t[p].l == t[p].r) return mnp = t[p].l, void(); pusd(p); 
        if(t[p << 1].mn == -1) Q2(p << 1); 
        else Q2(p << 1 | 1); 
    }
    vector < pii > P[M << 2]; 
    inline void ins(int p, int l, int r, int ql, int qr, pii v) {
        if(ql <= l && r <= qr) return P[p].pb(pii(n - std :: min(n + 0ll, v.fi), v.se)), void(); int mid = l + r >> 1; 
        if(ql <= mid) ins(p << 1, l, mid, ql, qr, v); if(qr > mid) ins(p << 1 | 1, mid + 1, r, ql, qr, v); 
    }
    int lst[M], tp; 
    std :: multiset < ll > pq[M]; 

    struct SGT2 {
        int l, r;
        pii mn; 
    } t2[M << 2];
    inline void byd2(int p, int l, int r) {
        t2[p].l = l, t2[p].r = r, t2[p].mn = pii(INFLL + 1, l); 
        if(l == r) return ; int mid = l + r >> 1; 
        byd2(p << 1, l, mid), byd2(p << 1 | 1, mid + 1, r);
    }
    pii pos; 
    inline void Q2(int p, int l, int r) {
        if(l <= t2[p].l && t2[p].r <= r) return pos = std :: min(pos, t2[p].mn), void(); 
        int mid = t2[p].l + t2[p].r >> 1; if(l <= mid) Q2(p << 1, l, r); if(r > mid) Q2(p << 1 | 1, l, r); 
    }
    inline void upd2(int p, int x, ll v) {
        if(t2[p].l == t2[p].r) return t2[p].mn = pii(v, x), void(); 
        int mid = t2[p].l + t2[p].r >> 1;
        if(x <= mid) upd2(p << 1, x, v); else upd2(p << 1 | 1, x, v); 
        t2[p].mn = std :: min(t2[p << 1].mn, t2[p << 1 | 1].mn); 
    }    struct que {
        int op, x; ll y; 
        que(int op = 0, int x = 0, ll y = 0) : op(op), x(x), y(y) {}
    } ;
    inline void solve(int p, int l, int r, ll ans) {
        vector < que > stk; 
        for(auto it : P[p]) {
            int x = it.fi; ll y = it.se; ll o = *pq[x].begin(); 
            pq[x].insert(y); 
            stk.pb(que(1, x, y)); 
            if(y < o) upd2(1, x, y);
            upd(1, x, n, -1); 
            if(t[1].mn == -1) {
                mnp = n + 1, Q2(1), pos = pii(INFLL + 1, 0); 
                Q2(1, 0, mnp); mnp = pos.se; 
                // printf("mnp = %d\n", mnp); 
                ll u = *pq[mnp].begin(); pq[mnp].erase(pq[mnp].begin()); 
                if((*pq[mnp].begin()) > u) upd2(1, mnp, *pq[mnp].begin()); 
                ans = std :: max(ans, u), upd(1, mnp, n, 1); 
                stk.pb(que(-1, mnp, u)); 
            } 
        }
        if(l == r) {
            printf("%lld\n", ans == INFLL ? -1 : ans); 
            if(r == q) exit(0); 
        }
        else {
            int mid = l + r >> 1;
            solve(p << 1, l, mid, ans), solve(p << 1 | 1, mid + 1, r, ans); 
        }
        while(!stk.empty()) {
            que z = stk.back(); stk.pop_back(); ll o = *pq[z.x].begin(); 
            if(z.op == 1) pq[z.x].erase(pq[z.x].find(z.y)), upd(1, z.x, n, 1), (z.y == o) && (upd2(1, z.x, *pq[z.x].begin()), 1); 
            if(z.op == -1) pq[z.x].insert(z.y), upd(1, z.x, n, -1), (z.y < o) && (upd2(1, z.x, z.y), 1);  
        }
    }
    inline void Marionette_() {
        n = read(), q = read(); 
        for(int i = 1; i <= n; ++i) scanf("%lld%lld", &a[i].fi, &a[i].se), (a[i].se == -1) && (a[i].se = INFLL);
        for(int i = 1; i <= q; ++i) {
            int id = read(); ll x, y; scanf("%lld%lld", &x, &y); 
            ins(1, 0, q, lst[id], i - 1, a[id]); 
            a[id].fi = x, a[id].se = ((~y) ? y : INFLL);
            lst[id] = i; 
        }
        for(int i = 0; i <= n; ++i) pq[i].insert(INFLL + 1); 
        for(int i = 1; i <= n; ++i) ins(1, 0, q, lst[i], q, a[i]); 
        byd(1, 0, n), byd2(1, 0, n); 
        solve(1, 0, q, 0); 
    }

    inline void mian() {
        int t = 1;
        // t = read();
        while (t--) Marionette_();
    }
}

signed main() {
    #ifdef LOCAL_DEBUG
//    freopen("in.txt", "r", stdin);
//    freopen("out.txt", "w", stdout);
    #endif
    Solver::mian();
    return 0;
}