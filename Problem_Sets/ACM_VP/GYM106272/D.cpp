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

const int M = 1e5 + 5;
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
    int n; 
    std :: string s, t; 
    int x[3], y[3], z[3]; 
    int mz[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}; 
    inline int get(int *u) {
        int s = 0; 
        for(int i = 2008; i < u[0]; ++i) s += 365 + (i % 4 == 0); 
        for(int i = 1; i < u[1]; ++i) s += mz[i] + ((u[0] % 4 == 0) && (i == 2)); 
        return s + u[2]; 
    }
    inline void Marionette_() {
        std :: cin >> n;
        std :: cin >> s >> t; 
        int S = 0; 
        for(int i = 0; i < 4; ++i) {
            x[0] = x[0] * 10 + s[i] - '0'; 
            y[0] = y[0] * 10 + t[i] - '0'; 
        }
        for(int i = 5; i < 7; ++i) {
            x[1] = x[1] * 10 + s[i] - '0'; 
            y[1] = y[1] * 10 + t[i] - '0';
        }
        for(int i = 8; i < 10; ++i) {
            x[2] = x[2] * 10 + s[i] - '0'; 
            y[2] = y[2] * 10 + t[i] - '0'; 
        }
        int X = get(x), Y = get(y); 
        for(int p = 0; p < n; ++p) {
            std :: string u; int w; 
            std :: cin >> u >> w; 
            z[0] = z[1] = z[2] = 0; 
        for(int i = 0; i < 4; ++i) {
            z[0] = z[0] * 10 + u[i] - '0';  
        }
        for(int i = 5; i < 7; ++i) {
            z[1] = z[1] * 10 + u[i] - '0'; 
        }
        for(int i = 8; i < 10; ++i) {
            z[2] = z[2] * 10 + u[i] - '0'; 
        } 
        int Z = get(z); 
        if(X <= Z && Z <= Y) S += w;  
        }
        std :: cout << S << '\n'; 
    }
    inline void mian() {
        int t = 1;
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