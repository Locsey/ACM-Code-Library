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

const int M = 1e6 + 5, C = 128; 
const int INF = 0x3f3f3f3f;
const int mod = 998244353;
const ll INFLL = 1e18;
const db eps = 1e-8;

namespace Solver {
    char s[M]; int n; 
    int sa[M], h[M], rk[M], tmp[M], buc[M], nrk[M]; 
    inline bool cmp(int x, int y, int len) {
        if(rk[x] < rk[y]) return 1; 
        return rk[x + len] < rk[y + len]; 
    }
    inline void SA() { memset(buc, 0, sizeof(buc)); 
        for(int i = 1; i <= n; ++i) buc[rk[i] = s[i]] ++; 
        for(int i = 1; i <= C; ++i) buc[i] += buc[i - 1]; 
        for(int i = n; i; --i) sa[buc[rk[i]] --] = i; 
        for(int len = 1, lst = C; len <= n; len <<= 1) {
            int cnt = 0; 
            for(int i = n - len + 1; i <= n; ++i) tmp[++cnt] = i; 
            for(int i = 1; i <= n ; ++i) if(sa[i] > len) tmp[++cnt] = sa[i] - len; 
            memset(buc, 0, sizeof(buc)); 
            for(int i = 1; i <= n; ++i) buc[rk[i]] ++; 
            for(int i = 1; i <= lst; ++i) buc[i] += buc[i - 1]; 
            for(int i = n; i; --i) sa[buc[rk[tmp[i]]] --] = tmp[i]; 
            for(int i = 1; i <= n; ++i) nrk[sa[i]] = nrk[sa[i - 1]] + cmp(sa[i - 1], sa[i], len); 
            for(int i = 1; i <= n; ++i) rk[i] = nrk[i]; 
            if((lst = rk[sa[n]]) == n) break;
        }
        for(int i = 1; i <= n; ++i) printf("%d ", sa[i]); 
        for(int i = 1, k = 0; i <= n; ++i) {
            if(k) --k; 
            while(s[i + k] == s[sa[rk[i] - 1] + k]) ++k;
            h[rk[i]] = k; 
        }
    }
    inline void Marionette_() {
        n = read(), scanf("%s", s + 1); 
        SA(); 
        ll ans = (ll)n * (n + 1) / 2; 
        for(int i = 2; i <= n ; ++i) ans -= h[i]; 
        std :: cout << ans; 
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