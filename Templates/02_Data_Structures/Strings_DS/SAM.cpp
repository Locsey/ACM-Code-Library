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

const int M = 2e6 + 5;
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
    int n, lst = 1, tot = 1; 
    char str[M]; 
    int sz[M], fa[M], ch[M][26], len[M]; 
    vi adj[M]; 
    inline void extend(int c) {
        int p = lst, cur = ++tot; lst = cur; 
        len[cur] = len[p] + 1, sz[cur] = 1; 
        while(p && !ch[p][c]) ch[p][c] = cur, p = fa[p]; 
        if(!p) return fa[cur] = 1, void(); 
        int q = ch[p][c]; 
        if(len[q] == len[p] + 1) return fa[cur] = q, void(); 
        int clone = ++tot; memcpy(ch[clone], ch[q], sizeof(ch[q])); 
        fa[clone] = fa[q], fa[q] = fa[cur] = clone, len[clone] = len[p] + 1;  
        while(p && ch[p][c] == q) ch[p][c] = clone, p = fa[p];  
    }
    ll ans; 
    inline void dfs(int x) {
        for(int &y : adj[x]) dfs(y), sz[x] += sz[y]; 
        if(sz[x] > 1) ans = std :: max(ans, (ll)len[x] * sz[x]); 
    }
    inline void Marionette_() {
        scanf("%s", str + 1), n = strlen(str + 1); 
        for(int i = 1; i <= n; ++i) extend(str[i] - 'a'); 
        for(int i = 2; i <= tot; ++i) adj[fa[i]].pb(i); 
        dfs(1); printf("%lld\n", ans); 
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
    // std::ios::sync_with_stdio(false);
    // std::cin.tie(nullptr);
    Solver::mian();
    return 0;
}