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
typedef std::pair<int, int> pii;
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

char _st; 
const int M = 5e5 + 5, N = 3e7 + 5; 
const int INF = 0x3f3f3f3f;
const int mod = 998244353;
const ll INFLL = 1e18;
const db eps = 1e-8;

namespace Solver {
    int n, k, q, tot, sgn, cnt; ll ans; 
    struct que {
        int k, u, v; 
    } qu[M]; 
    std :: unordered_map < int, int > id[M], zz[M]; 
    vi P[M], Q[M << 2]; 
    int f[M << 2], sz[M << 2]; ull rnd[M << 2], hs[M]; 
    std :: mt19937_64 rng(time(NULL)); 
    inline void New(int k, int x) {id[k][x] = ++tot; f[tot] = tot, sz[tot] = 1, rnd[tot] = rng();}
    inline int find(int x) {return f[x] == x ? x : find(f[x]);}
    int head[N], nxt[N]; ull to[N]; int ct[N], vis[N]; 
    inline void oo(ull v, int o) {
        const int c = v % N; if(vis[c] ^ sgn) vis[c] = sgn, head[c] = 0; 
        for(int i = head[c]; i; i = nxt[i]) if(to[i] == v) {
            if(!o) return --ct[i], ans -= ct[i], void(); 
            if(o) return ans += ct[i], ++ct[i], void(); 
        }
        to[++cnt] = v, nxt[cnt] = head[c], head[c] = cnt, ct[cnt] = 1; 
    }
    inline void merge(int k, int u, int v) {
        if(zz[k][u] ^ sgn) zz[k][u] = sgn, New(k, u); 
        if(zz[k][v] ^ sgn) zz[k][v] = sgn, New(k, v); 
        u = id[k][u], v = id[k][v]; 
        u = find(u), v = find(v); if(u == v) return ; 
        if(sz[u] < sz[v]) std :: swap(u, v); 
        for(int &x : Q[v]) {
            oo(hs[x], 0); 
            hs[x] ^= rnd[v] ^ rnd[u];
            oo(hs[x], 1); 
        }
        Q[u].insert(Q[u].end(), Q[v].begin(), Q[v].end()), vi().swap(Q[v]); 
        f[v] = u, sz[u] += sz[v] == sz[u]; 
    }
    vi z; 
    inline void Marionette_() {
        n = read(), k = read(), q = read(); ++sgn; 
        for(int i = 1, u, v; i <= q; ++i) {
            qu[i].k = read(), u = read(), v = read(); 
            qu[i].u = u, qu[i].v = v; 
            P[u].pb(qu[i].k), P[v].pb(qu[i].k); 
            z.pb(u), z.pb(v); 
        }
        std :: sort(all(z)), z.erase(std :: unique(all(z)), z.end()); 
        for(int &i : z) {
            std :: sort(all(P[i])); 
            P[i].erase(std :: unique(all(P[i])), P[i].end()); 
            if(P[i].size() == k) {
                hs[i] = 0; 
                for(int t = 1; t <= k; ++t) zz[t][i] = sgn, New(t, i), hs[i] ^= rnd[tot], Q[tot].pb(i); 
                oo(hs[i], 1); 
            }
        }
        for(int i = 1; i <= q; ++i) merge(qu[i].k, qu[i].u, qu[i].v), printf("%lld\n", ans); 
        while(tot) f[tot] = sz[tot] = 0, vi().swap(Q[tot]), tot --; 
        ans = tot = cnt = 0; for(int &i : z) P[i].clear(); 
    }

    inline void mian() {
        int t = 1;
        t = read();
        while (t--) Marionette_();
    }
}

char _ed; 
int main() {
    fprintf(stderr, "%.3lfMB\n", (&_st - &_ed) / 1048576.); 
    srand(time(NULL)); 
    #ifdef LOCAL_DEBUG
//    freopen("in.txt", "r", stdin);
//    freopen("out.txt", "w", stdout);
    #endif
    Solver::mian();
    return 0;
}