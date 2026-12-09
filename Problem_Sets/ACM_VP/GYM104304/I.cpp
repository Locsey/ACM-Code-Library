#include <bits/stdc++.h>

const int M = 2e6 + 5; 

int n, a[M], g, k, s[M], bel[M], b[M], c[M]; 

inline int gcd(int a, int b) {return !b ? a : gcd(b, a % b);}

inline int nxt(int x) {x += k; if(x >= n) x -= n; return x; }
inline void solve() {
    std :: cin >> n >> k; 
    g = gcd(n, k); 
    for(int i = 0; i < g; ++i) s[i] = 0; 
    for(int i = 0; i < n; ++i) std :: cin >> a[i], a[i] ^= 1, bel[i] = (i < g ? i : bel[i - g]); 

    for(int i = 0; i < n; ++i) {
        int w = a[i] ^ (i ? a[i - 1] : a[n - 1]); 
        c[i] = w; 
        s[bel[i]] ^= w; 
    }
    for(int i = 0; i < g; ++i) if(s[i]) return puts("-1"), void(); 
    for(int i = 0; i < g; ++i) {
        b[i] = 0; int cur = nxt(i), lst = i; 
        while(cur ^ i) b[cur] = b[lst] ^ c[cur], lst = cur, cur = nxt(cur); 
    }
    int cnt = n / g, S = 0; 
    if(!((k / g) & 1)) {
        int w = 0; 
        for(int i = 0; i < k; ++i) w ^= b[i]; 
        if(w != a[k - 1]) return puts("-1"), void(); 
        for(int i = 0; i < g; ++i) {
            int u = 0;
            for(int j = i; j < n; j += g) u += b[j]; 
            if(u > cnt - u) {
                for(int j = i; j < n; j += g) b[j] ^= 1; 
                u = cnt - u; 
            }
            S += u; 
        }
        std :: cout << S << '\n'; 
        for(int i = 0; i < n; ++i) if(b[i]) std :: cout << i << ' ';
        puts(""); 
        return  ;
    }
    else {
        int mn = n, pos = -1; 
        for(int i = 0; i < g; ++i) {
            int u = 0;
            for(int j = i; j < n; j += g) u += b[j]; 
            if(u > cnt - u) {
                for(int j = i; j < n; j += g) b[j] ^= 1; 
                u = cnt - u; 
            }
            S += u; int dlt = std :: abs(2 * u - cnt); 
            if(dlt < mn) mn = dlt, pos = i; 
        }
        int u = 0; for(int i = 0; i < k; ++i) u ^= b[i]; 
        if(u ^ a[k - 1]) {
            S += mn; 
            for(int j = pos; j < n; j += g) b[j] ^= 1; 
        }
        std :: cout << S << '\n'; 
        for(int i = 0; i < n; ++i) if(b[i]) std :: cout << i << ' '; 
        puts(""); return ; 
    }
}
int main() {
    int t; 
    std :: cin >> t; 
    while(t --) solve(); 
}

// 4
// 5 2
// 0 0 0 0 0
// 5 3
// 0 0 0 0 0
// 6 4
// 1 1 1 1 1 1
// 10 6
// 1 0 1 0 1 0 1 0 1 0

// 1
// 5 2
// 0 0 0 0 0 