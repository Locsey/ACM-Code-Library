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

const int M = 2e5 + 5;
const int INF = 0x3f3f3f3f;
const int mod = 998244353;
const ll INFLL = 1e18;
const db eps = 1e-8;

namespace Solver {
    int n, a[M], b[M]; 
    vi adj[M]; ll dp[M][2]; 
    inline void dfs(int x, int fa) {
        vll son; dp[x][0] = dp[x][1] = 0;
        ll s = 0, u = 0; 
        for(int &y : adj[x]) if(y ^ fa) {
            dfs(y, x), s += std :: max(dp[y][0], dp[y][1]);
            son.pb(dp[y][0] - dp[y][1]), u += dp[y][1]; 
        }
        dp[x][0] = dp[x][1] = s;
        int sz = son.size();
        std :: sort(all(son)), std :: reverse(all(son));  
        if(sz >= a[x]) { 
            ll cur = u; 
            for(int i = 0; i < a[x]; ++i) cur += son[i];
            dp[x][0] = std :: max(dp[x][0], cur + b[x]); 
        }
        if(sz + 1 >= a[x] && a[x] >= 1) {
            ll cur = u; 
            for(int i = 0; i < a[x] - 1; ++i) cur += son[i];
            dp[x][1] = std :: max(dp[x][1], cur + b[x]); 
        }
    }
    inline void Marionette_() {
        n = read(); 
        for(int i = 1; i <= n; ++i) a[i] = read(); 
        for(int i = 1; i <= n; ++i) b[i] = read(); 
        for(int i = 1, x, y; i < n; ++i) x = read(), y = read(), adj[x].pb(y), adj[y].pb(x);
        dfs(1, 0);
        std :: cout << dp[1][0] << '\n';
        for(int i = 1; i <= n; ++i) adj[i].clear(); 
    }

    inline void mian() {
        int t = 1;
        t = read();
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