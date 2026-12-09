
#include <bits/stdc++.h>
#define int long long 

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
typedef std::pair<int, int> pii;
typedef vector<int> vi;
typedef vector<ll> vll;

const int M = 2e5 + 5;
const int INF = 0x3f3f3f3f;
const int mod = 998244353;
const ll INFLL = 1e18;
const db eps = 1e-8;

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

namespace Solver {
    int n, q;
    const ll INF = 1e18; 
    vi adj[M]; 
    int A[M], B[M], C[M];
    int sz[M], prt[M], son[M], d[M], top[M]; 
    int dfn[M], sgn, fp[M]; 
    struct info {
        int A, AS, B, BS, C, S; 
        info(int A = -INF, int AS = -INF, int B = -INF, int BS = -INF, int C = -INF, int S = 0) : A(A), AS(AS), B(B), BS(BS), C(C), S(S) {}
        inline info operator + (const info &rhs) const {
            return info(std :: max(A, rhs.A), std :: max(AS + rhs.S, rhs.AS), std :: max(B, rhs.B), std :: max(BS + rhs.S, rhs.BS), std :: max(std :: max(C + rhs.S, rhs.C), std :: max(A + rhs.BS, B + rhs.AS)), S + rhs.S); 
        }
    } ; 
    struct SGT {
        int l, r;
        info a, b; 
    } t[M << 2]; 
    inline void dfs(int x, int fa) {
        d[x] = d[fa] + 1, prt[x] = fa, sz[x] = 1; 
        for(int &y : adj[x]) if(y ^ fa) {
            dfs(y, x), sz[x] += sz[y]; 
            if(sz[y] >= sz[son[x]]) son[x] = y; 
        }
    }
    inline void dfs2(int x, int tp) {
        top[x] = tp, fp[dfn[x] = ++sgn] = x; if(son[x]) dfs2(son[x], tp); 
        for(int &y : adj[x]) if(y != prt[x] && y != son[x]) dfs2(y, y); 
    }
    inline int lca(int x, int y) {
        while(top[x] ^ top[y]) (d[top[x]] > d[top[y]]) ? x = prt[top[x]] : y = prt[top[y]]; 
        return d[x] < d[y] ? x : y; 
    }
    int f[4]; 
    inline void chkmx(int &x, int y) {if(x < y) x = y;}
    inline void pus(int p) {
        t[p].a = t[p << 1 | 1].a + t[p << 1].a;
        t[p].b = t[p << 1].b + t[p << 1 | 1].b; 
    }
    inline void byd(int p, int l, int r) {
        t[p].l = l, t[p].r = r; 
        if(l == r) {
            int x = fp[l]; 
            t[p].a = t[p].b = info(A[x], A[x], B[x], B[x], -1e18, C[x]);
            return ; 
        } 
        int mid = l + r >> 1; 
        byd(p << 1, l, mid), byd(p << 1 | 1, mid + 1, r);
        pus(p); 
    }
    info cu, cv, a1, a2; 
    inline void Q1(int p, int l, int r) {
        if(l <= t[p].l && t[p].r <= r) return cv = cv + t[p].b, void(); 
        int mid = t[p].l + t[p].r >> 1; 
        if(l <= mid) Q1(p << 1, l, r); if(r > mid) Q1(p << 1 | 1, l, r); 
    }
    inline void Q2(int p, int l, int r) {
        if(l <= t[p].l && t[p].r <= r) return cu = cu + t[p].a, void(); 
        int mid = t[p].l + t[p].r >> 1; 
        if(r > mid) Q2(p << 1 | 1, l, r); if(l <= mid) Q2(p << 1, l, r); 
    }
    inline ll ask(int u, int v, int w) {
        a1 = info(-1e18, -1e18, -1e18, -1e18, w, 0), a2 = info(); 
        while(top[u] ^ top[v]) {
            if(d[top[u]] > d[top[v]]) cu = info(), Q2(1, dfn[top[u]], dfn[u]), a1 = a1 + cu, u = prt[top[u]]; 
            else cv = info(), Q1(1, dfn[top[v]], dfn[v]), a2 = cv + a2, v = prt[top[v]]; 
        }
        if(d[u] > d[v]) cu = info(), Q2(1, dfn[v], dfn[u]), a1 = a1 + cu; 
        else cv = info(), Q1(1, dfn[u], dfn[v]), a2 = cv + a2; 
        info an = a1 + a2; 
        return an.C; 
    }
    inline void trans(int x) {
        chkmx(f[3], std :: max(std :: max(f[1] + B[x], f[2] + A[x]), f[3] + C[x])); 
        chkmx(f[1], A[x]), chkmx(f[2], B[x]); 
    }
    inline void Marionette_() {
        n = read(), q = read(); 
        for(int i = 1; i <= n; ++i) A[i] = read(); 
        for(int i = 1; i <= n; ++i) B[i] = read(); 
        for(int i = 1; i <= n; ++i) C[i] = read(); 
        for(int i = 1, x, y; i < n; ++i) {
            x = read(), y = read(); 
            adj[x].pb(y), adj[y].pb(x); 
        }
        dfs(1, 0), dfs2(1, 1); 
        byd(1, 1, n); 
        while(q --) {
            int x = read(), y = read(), w = read(); 
            printf("%lld\n", ask(x, y, w)); 
            // while(x ^ z) u.pb(x), x = prt[x]; u.pb(z); 
            // while(y ^ z) v.pb(y), y = prt[y]; std :: reverse(all(v)); 
            // for(int &p : v) u.pb(p); memset(f, 0, sizeof(f)), f[3] = w; 
            // for(int &p : u) trans(p); 
            // printf("%d\n", f[3]); 
        }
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