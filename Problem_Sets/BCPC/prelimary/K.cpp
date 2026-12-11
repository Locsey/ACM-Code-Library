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

const int M = 42, N = (1 << 24); 
const int INF = 0x3f3f3f3f;
const int mod = 998244353;
const ll INFLL = 1e18;
const db eps = 1e-8;

namespace Solver {
    int n, m, c[M], ans, mn, ss[M]; 
    bool vis[M], go[M][M]; 
    vi adj[M], bel[3], G[M][2], A, B; 
    int dp[N], nxt[M][M][M], id[M], fc[M], go1[M], go2[M]; 
    inline void chkmx(int &x, const int &y) {if(x < y) x = y;}
    inline void chkmn(int &x, const int &y) {if(x > y) x = y;}
    // inline void dfs(int x, int cur) {
    //     if(cur > ans) ans = cur; 
    //     if(x == S) return ; 
    //     if(cur + S - x <= ans) return ; 
    //     int u = bel[mn][x]; 
    //     for(int &y : G[u][0]) if(!vis[y]) {
    //         for(int &z : G[u][1]) if(!vis[z] && go[y][z]) {
    //             vis[y] = vis[z] = 1; 
    //             dfs(x + 1, cur + 1); 
    //             vis[y] = vis[z] = 0; 
    //         }
    //     }
    //     dfs(x + 1, cur); 
    // }
    inline void Marionette_() {
        n = read(), m = read(), ans = 0; 
        for(int i = 0; i < n; ++i) c[i] = read(), bel[c[i]].pb(i); 
        for(int i = 1, x, y; i <= m; ++i) x = read() - 1, y = read() - 1, go[x][y] = go[y][x] = 1, adj[x].pb(y), adj[y].pb(x); 
        int mx = 0; for(int i = 1; i < 3; ++i) if(sz(bel[i]) > sz(bel[mx])) mx = i; 
        int x = (mx + 1) % 3, y = 3 - x - mx;  
        int tot = 0, tot2 = 0; 
        for(int &u : bel[x]) go1[tot] = u, id[u] = tot ++; int t2 = tot; 
        for(int &v : bel[y]) go2[tot - t2] = v, id[v] = tot ++; 
        for(int &u : bel[mx]) fc[tot2] = u, id[u] = tot2 ++; 
        for(int &u : bel[x]) for(int &v : bel[y]) {
            nxt[u][v][tot2] = tot2; 
            for(int j = tot2 - 1, w; ~j; --j) {
                w = fc[j]; 
                if(go[u][w] && go[v][w]) nxt[u][v][j] = j; 
                else nxt[u][v][j] = nxt[u][v][j + 1]; 
            }
        }
        int S = (1 << tot); dp[0] = -1; 
        for(int s = 1; s < S; ++s) {
            dp[s] = tot2; 
            int a = s & ((1 << t2) - 1), b = (s >> t2) & ((1 << tot - t2) - 1); 
            if(__builtin_popcount(a) == __builtin_popcount(b)) {
                int oo = __builtin_popcount(a); 
                for(int j = 0; j < t2; ++j) if((a >> j) & 1) A.pb(j); 
                for(int j = 0; j < tot - t2; ++j) if((b >> j) & 1) B.pb(j); 
                for(int &u : A) for(int &v : B) if(go[go1[u]][go2[v]]) {
                    int z = dp[s ^ (1 << u) ^ (1 << (v + t2))]; 
                    if(z + 1 < tot2) {
                        int q = nxt[go1[u]][go2[v]][z + 1];
                        if(q < tot2) chkmn(dp[s], q), chkmx(ans, oo); 
                    }
                }
            }
            A.clear(), B.clear(); 
        }
        printf("%d\n", ans); 
        for(int i = 0; i < n; ++i) adj[i].clear(); 
        for(int i = 0; i < 3; ++i) bel[i].clear(); memset(go, 0, sizeof(go)); 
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
    Solver::mian();
    return 0;
}