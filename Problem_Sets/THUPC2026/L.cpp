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

const int M = 2005; 
const int INF = 0x3f3f3f3f;
const int mod = 1e9 + 7;
const ll INFLL = 1e18;
const db eps = 1e-8;

namespace Solver {
    int n, k, a[M], id[M], ans; 
    int dis[M][M], rt, d[M], can[M], dp[M]; 
    vi adj[M]; 
    inline void dfs(int x, int fa, int d) {
        dis[rt][x] = d;
        for(int &y : adj[x]) if(y ^ fa) dfs(y, x, d + 1); 
    }
    int rk[M], to[M], L[M], R[M], sgn, w[M], pw[M], prt[M]; 
    inline void dfs2(int x, int fa) {
        L[x] = ++sgn, w[x] = can[x] = 0; 
        for(int &y : adj[x]) if(y ^ fa) d[y] = d[x] + 1, dfs2(y, x); 
        R[x] = sgn; 
    }
    inline int add(int x, int y) {return (x += y) >= mod ? x - mod : x;}
    inline int dec(int x, int y) {return (x -= y) < 0 ? x + mod : x;}
    inline void dfs3(int x, int fa) {
        prt[x] = fa; 
        if(d[x] == k - 1) to[x] = rt;
        if(d[x] >= k) {
            int z = to[fa]; 
            for(int &y : adj[z]) if(y != prt[z]) {
                if(L[y] <= L[x] && R[x] <= R[y]) {to[x] = y; break;}
            }
        }
        if(rk[x] > rk[rt] && a[x] - a[rt] == d[x] - 2 * k && d[x] >= k) can[x] = 1, w[to[x]] ++; 
        for(int &y : adj[x]) if(y ^ fa) dfs3(y, x); 
    }
    inline void dfs4(int x, int fa) {
        dp[x] = 0; int prd = 1;
        for(int &y : adj[x]) if(y ^ fa) d[y] = d[x] + 1, dfs4(y, x), prd = add(prd, dp[y]); 
        can[x] = (rk[x] > rk[rt] && a[x] - a[rt] == d[x] - 2 * k); 
        dp[x] = (ll)prd * (1 + can[x]) % mod; dp[x] = dec(dp[x], 1); 
    }
    inline void dfs5(int x, int fa) {
        dp[x] = 0; int A = 1, B = 0; 
        for(int &y : adj[x]) if(y ^ fa) {
            dfs5(y, x); 
            B = add((ll)B * add(w[y], 1) % mod, (ll)A * dp[y] % mod); 
            A = (ll)A * add(w[y], 1) % mod;
        }
        dp[x] = add(dec(A, 1), B); 
    }
    inline void Marionette_() {
        n = read(), k = read(); 
        for(int i = 1, x, y; i < n; ++i) x = read(), y = read(), adj[x].pb(y), adj[y].pb(x); pw[0] = 1; 
        for(int i = 1; i <= n; ++i) a[i] = read(), pw[i] = add(pw[i - 1], pw[i - 1]); 
        int S = n, S2 = 0; 
        for(int i = 1; i <= n; ++i) rt = i, dfs(i, 0, 0); 
        for(int i = 1; i <= n; ++i) for(int j = i + 1; j <= n; ++j) if(std :: abs(a[j] - a[i]) == dis[i][j] + k) ++S2; 
        if(k > 0 || ((-k) & 1)) return printf("%d\n", S + S2), void(); 
        std :: iota(id + 1, id + n + 1, 1), std :: sort(id + 1, id + n + 1, [](int x, int y) {return a[x] < a[y];}); 
        k = (-k) / 2, ans = 0;  
        for(int i = 1; i <= n; ++i) rk[id[i]] = i; 
        if(!k) {
            for(int i = 1; i <= n; ++i) {
                rt = id[i], d[rt] = 0, dfs4(rt, 0);
                ans = add(ans, dp[rt] + 1); 
            }
        }
        else {
                for(int i = 1; i <= n; ++i) {
                rt = id[i], d[rt] = sgn = prt[rt] = 0, dfs2(id[i], 0), dfs3(id[i], 0); 
                dfs5(rt, 0); 
                ans = add(ans, dp[rt] + 1); 
            }

        }

        printf("%d\n", ans); 
    }
    inline void clr() {
        for(int i = 1; i <= n; ++i) adj[i].clear(); 
    }
    inline void mian() {
        int t = 1;
        t = read();
        while (t--) Marionette_(), clr(); 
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