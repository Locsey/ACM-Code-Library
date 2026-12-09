#include <bits/stdc++.h>
#include <cassert>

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
    int n, q, a[M];
    vector < pii > adj[M]; 
    vi G[M]; 
    int euler[M], sgn, to[M], fe[M];
    const int B = 355;
    int cn[B][100005], cnt[M], L[M], R[M], sz[M], son[M], top[M], prt[M], dfn[M], d[M]; 
    vi big; 
    inline void dfs(int x, int fa) {
        euler[++sgn] = x, L[x] = sgn, sz[x] = 1, d[x] = d[fa] + 1, prt[x] = fa; 
        for(auto &z : adj[x]) {
            int y = z.fi, c = z.se; if(y == fa) continue ;
            G[x].pb(y); 
            to[y] = c, cnt[c] ++, dfs(y, x); 
            sz[x] += sz[y]; (sz[y] >= sz[son[x]]) && (son[x] = y); 
        }
        euler[++sgn] = x, R[x] = sgn; 
    }
    int h[M], num[M], tot; 
    inline void dfs2(int x, int fa) {
        for(int i = 0; i < tot; ++i) cn[i][x] = cn[i][fa]; 
        if(cnt[to[x]] >= B) cn[num[to[x]]][x] ++, to[x] = -1; 
        for(int &y : G[x]) dfs2(y, x); 
    }
    inline void dfs3(int x, int tp) {
        top[x] = tp, dfn[x] = ++sgn; if(son[x]) dfs3(son[x], tp); 
        for(int &y : G[x]) if(y != prt[x] && y != son[x]) dfs3(y, y); 
    }
    inline int lca(int x, int y) {
        while(top[x] ^ top[y]) (d[top[x]] > d[top[y]]) ? x = prt[top[x]] : y = prt[top[y]]; 
        return d[x] < d[y] ? x : y; 
    }
    int bel[M], ans[M];
    struct query {
        int l, r, k, id;
        query(int l = 0, int r = 0, int k = 0, int id = 0) : l(l), r(r), k(k), id(id) {}
        inline bool operator < (const query &rhs) const {
            return (bel[l] ^ bel[rhs.l]) ? l < rhs.l : ((bel[l] & 1) ? r < rhs.r : r > rhs.r); 
        }
    } que[M]; 
    int fc[M]; 
    inline void add(int x) {
        x = euler[x]; h[x] ^= 1; if(to[x] == -1) return ; 
        if(cnt[to[x]] < 0) exit(0); 
        if(h[x]) {
            fc[cnt[to[x]]] --;
            ++cnt[to[x]]; 
            fc[cnt[to[x]]] ++; 
        }
        else {
            fc[cnt[to[x]]] --; 
            --cnt[to[x]]; 
            fc[cnt[to[x]]] ++; 
        }
    }
    inline void Marionette_() {
        n = read(); 
        for(int i = 1, x, y, z; i < n; ++i) {
            x = read(), y = read(), z = read(); 
            adj[x].pb(pii(y, z)), adj[y].pb(pii(x, z)); 
        }
        dfs(1, 0); 
        for(int i = 1; i <= n; ++i) if(cnt[i] >= B) num[i] = tot ++, big.pb(i); 
        for(int i = 1; i <= sgn; ++i) bel[i] = (i - 1) / B + 1; 
        dfs2(1, 0); sgn = 0; int qc; 
        dfs3(1, 1); to[1] = -1; 
        q = read() ; 
        // for(int i = 1; i <= 2 * n; ++i) printf("%d ", euler[i]); 
        // puts(""); 
        fc[0] = n - tot, memset(cnt, 0, sizeof(cnt)); 
        for(int i = 1; i <= q; ++i) {
            int x = read(), y = read(), k = read(), z = lca(x, y); 
            for(int &b : big) {
                int id = num[b]; 
                int c = cn[id][x] + cn[id][y] - 2 * cn[id][z]; 
                if(c >= k) ans[i] ++; 
            }
            if(k >= B) continue ; 
            if(L[x] > L[y]) std :: swap(x, y); 
            if(x ^ y) {
                if(L[x] <= L[y] && R[y] <= R[x]) que[++qc] = query(L[x] + 1, L[y], k, i); 
                else que[++qc] = query(R[x], L[y], k, i); 
            }
        }
        std :: sort(que + 1, que + qc + 1); int l = 1, r = 0; 
        for(int i = 1; i <= qc; ++i) {
            int ql = que[i].l, qr = que[i].r, k = que[i].k, s = 0; 
            while(r < qr) add(++r); while(l > ql) add(--l); 
            while(r > qr) add(r --); while(l < ql) add(l ++); 
            if(k < B) {for(int j = k; j < B; ++j) s += fc[j]; ans[que[i].id] += s;} 
        }
        for(int i = 1; i <= q; ++i) printf("%d\n", ans[i]); 
    }

    inline void mian() {
        int t = 1;
        // t = read();
        while (t--) Marionette_();
    }
}

int main() {
    #ifdef LOCAL_DEBUG
//    freopen("in.txt", "r", stdin);
//    freopen("out.txt", "w", stdout);
    #endif
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    Solver::mian();
    return 0;
}