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
    int n, D, len; 
    int a[M], h[M]; 
    int ned[M], S; 
    vi an, pos; 
    ull cur[M], tmp[M]; 
    inline void dfs(int x) {
        if(h[x]) return ned[x] ++, S ++, h[x] --, void(); 
        dfs(x >> 1), dfs(x >> 1); 
    }
    inline void XOR(int k) {
        for(int i = 0; i < len; ++i) tmp[i] = 0; 
        int z = k / 64, r = k & 63; ull lst = 0; 
        for(int i = 0; i + z < len; ++i) {
            tmp[i + z] = lst | ((cur[i] << r));
            lst = (r) ? cur[i] >> (64 - r) : 0; 
        }
        for(int i = z; i < len; ++i) cur[i] ^= tmp[i]; 
    }
    inline int get(int k) {
        return (cur[k >> 6] >> (k & 63)) & 1ULL; 
    }
    int L; 
    inline void Marionette_() {
        n = read(), D = read();  
        L = len = 0; while(L <= D) L += 64, ++len;  
        for(int i = 0; i < len; ++i) cur[i] = 0; 
        for(int i = 1, x; i <= n; ++i) a[i] = read(), h[a[i]] ++; 
        cur[0] = 1; int op = 1, c1 = 0, hig = 0; 
        an.clear(), pos.clear(); 
        for(int i = 0; i <= D; ++i) {
            int x; x = read(), c1 += x; 
            if(!op) continue ; 
            if(x ^ get(i)) {
                if(!h[i]) op = 0; 
                else {
                    hig += i; if(hig > D) {op = 0; continue ;}
                    h[i] --, pos.pb(i); 
                    XOR(i);
                }
            }
            if(2 * i <= D) h[2 * i] += h[i] >> 1; 
        }
        puts(op ? "YES" : "NO"); 
        if(op) {
            for(int i = 0; i <= D; ++i) h[i] = 0; 
            for(int i = 1; i <= n; ++i) h[a[i]] ++; 
            S = 0; 
            for(int &x : pos) dfs(x);
            std :: cout << S << '\n'; 
            for(int i = 1; i <= n; ++i) if(ned[a[i]]) cout << i << ' ', ned[a[i]] --; 
            puts(""); 
        }
        for(int i = 0; i <= D; ++i) h[i] = 0; 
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