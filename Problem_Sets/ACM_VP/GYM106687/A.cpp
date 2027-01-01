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

const int M = 3e5 + 5;
const int INF = 0x3f3f3f3f; 
const int mod = 998244353;
const ll INFLL = 1e18;
const db eps = 1e-8;

namespace Solver {
    int n, tot, a[M], rt; 
    struct SGT {
        int l, r, sz; 
    } t[M << 5]; 
    inline void ins(int &p, int l, int r, int x) {
        if(!p) p = ++tot; t[p].sz ++; if(l == r) return ; 
        int mid = l + r >> 1; if(x <= mid) ins(t[p].l, l, mid, x); else ins(t[p].r, mid + 1, r, x); 
    }
    inline int Q(int p, int l, int r, int ql, int qr) { 
        if(!p) return 0; if(ql <= l && r <= qr) return t[p].sz; int mid = l + r >> 1, s = 0; 
        if(ql <= mid) s += Q(t[p].l, l, mid, ql, qr); if(qr > mid) s += Q(t[p].r, mid + 1, r, ql, qr); return s; 
    }
    inline void Marionette_() {
        n = read(); while(tot) t[tot].l = t[tot].r = t[tot].sz = 0, --tot; rt = 0; 
        for(int i = 1; i <= n; ++i) a[i] = read(); 
        int z = (int)(1e9) + n; 
        for(int i = 1; i <= n; ++i) {
            int x = a[i]; 
            int l = x, r = z, ans = x; while(l <= r) {int mid = l + r >> 1; if(Q(1, 1, z, x, mid) <= mid - x) ans = mid, r = mid - 1; else l = mid + 1;}
            printf("%d ", ans); ins(rt, 1, z, ans);  
        }
        puts(""); 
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