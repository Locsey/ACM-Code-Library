#include <bits/stdc++.h>

namespace SA {
    const int M = 1e6 + 5, C = 128; 
    int n, m;  
    int buc[M], sa[M], rk[M], tmp[M], nrk[M], ht[M]; 
    char s[M]; 
    inline bool cmp(int x, int y, int len) {
        if(rk[x] < rk[y]) return 1; 
        return rk[x + len] < rk[y + len]; 
    }
    inline void SA() {
        memset(buc, 0, sizeof(buc)); 
        for(int i = 1; i <= n; ++i) buc[rk[i] = s[i]] ++; 
        for(int i = 1; i < C; ++i) buc[i] += buc[i - 1]; 
        for(int i = n; i; --i) sa[buc[rk[i]] --] = i;
        for(int len = 1; len <= n; len <<= 1) {
            int cnt = 0; 
            for(int i = n - len + 1; i <= n; ++i) tmp[++cnt] = i; 
            for(int i = 1; i <= n; ++i) if(sa[i] > len) tmp[++cnt] = sa[i] - len; 
            for(int i = 1; i <= n; ++i) buc[i] = 0; 
            for(int i = 1; i <= n; ++i) buc[rk[tmp[i]]] ++; 
            for(int i = 1; i <= n; ++i) buc[i] += buc[i - 1]; 
            for(int i = n; i; --i) sa[buc[rk[tmp[i]]] --] = tmp[i]; 
            int nd = 0; 
            for(int i = 1; i <= n; ++i) nrk[sa[i]] = cmp(sa[i - 1], sa[i], len) + nrk[sa[i - 1]]; 
            for(int i = 1; i <= n; ++i) rk[i] = nrk[i]; 
            if(nrk[sa[n]] == n) break ; 
        }
        int k = 0; 
        for(int i = 1; i <= n; ++i) {
            if(k) --k; 
            while(s[i + k] == s[sa[rk[i] - 1] + k]) ++k;
            ht[rk[i]] = k; 
        }
    }
    inline void solve() {
        scanf("%s", s + 1), n = strlen(s + 1); 
        SA();
        for(int i = 1; i <= n; ++i) printf("%d ", SA :: sa[i]); 
    }
}

int main() {
    SA :: solve(); 
}
