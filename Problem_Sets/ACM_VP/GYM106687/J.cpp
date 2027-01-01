#include <bits/stdc++.h>
#include <cassert> 

const int M = 1e6 + 5; 

namespace Polynomials {
    const int mod = 998244353; 
    const int G = 3; 
    using ll = long long; 
    using std :: vector; 
    #define vi vector < int > 
    #define Poly vi 
    #define pb push_back
    #define sz(A) (A).size()
    #define all(A) (A).begin(), A.end() 
    vi rev, inv = {1, 1}, fac = {1, 1}, ifac = {1, 1}; 
    inline void init_inv(int n) {
        int N = inv.size();
        if(N < n) {
            inv.resize(n), fac.resize(n), ifac.resize(n); 
            for(int i = N; i < n; ++i) inv[i] = 1ll * inv[mod % i] * (mod - mod / i) % mod;
            for(int i = N; i < n; ++i) fac[i] = (ll)fac[i - 1] * i % mod, ifac[i] = (ll)ifac[i - 1] * inv[i] % mod; 
        }
    }
    inline int norm(int x) {
        if(x >= mod) x -= mod; 
        if(x < 0) x += mod;
        return x; 
    }
    inline int binom(int n, int m) {if(n < 0 || m < 0 || n < m) return 0; return (ll)fac[n] * ifac[m] % mod * ifac[n - m] % mod;}
    inline int add(int x, int y) {return (x += y) >= mod ? x - mod : x;}
    inline int dec(int x, int y) {return (x -= y) < 0 ? x + mod : x;}
    inline void Add(int &x, const int y) {x = add(x, y);}
    inline void Dec(int &x, const int y) {x = dec(x, y);}
    inline int qpow(int a, int b, int p) {
        int s = 1; 
        for(int bas = a; b; b >>= 1, bas = (ll)bas * bas % p)
            if(b & 1) s = (ll)s * bas % p;
        return s; 
    }
    inline void init_rev(int n) {
        if(sz(rev) ^ n) {
            rev.resize(n); 
            for(int i = 1; i < n; ++i) rev[i] = (rev[i >> 1] >> 1) | (i & 1 ? (n >> 1) : 0); 
        }
    }
    inline void Print(Poly a) {
        int n = a.size(); 
        for(int i = 0; i < n; ++i) printf("%d ", a[i]); 
        puts(""); 
    }
    inline Poly Read(int n) {
        Poly a(n); for(int &x : a) scanf("%d", &x), x = norm(x);  
        return a; 
    }
    inline void DFT(Poly &a) {
        int n = a.size(); 
        if(n == 1) return ; 
        init_rev(n); 
        for(int i = 0; i < n; ++i) if(i < rev[i]) std :: swap(a[i], a[rev[i]]); 
        Poly temp(n >> 1); temp[0] = 1; 
        for(int i = 1; i < n; i <<= 1) {
            int w = qpow(G, (mod - 1) / (i << 1), mod);
            for(int j = 1; j < i; ++j) temp[j] = (ll)temp[j - 1] * w % mod; 
            for(int j = 0; j < n; j += (i << 1)) 
                for(int k = 0, *x = &a[j], *y = &a[j | i], *z = &temp[0], v; k < i; ++k, ++x, ++y, ++z) {
                    v = (ll)(*z) * (*y) % mod; 
                    (*y) = dec(*x, v), (*x) = add(*x, v); 
                }
        }
    }
    inline void IDFT(Poly &a) {
        int n = a.size(); 
        if(n == 1) return ; 
        init_rev(n); 
        for(int i = 0; i < n; ++i) if(i < rev[i]) std :: swap(a[i], a[rev[i]]); 
        Poly temp(n >> 1); temp[0] = 1; 
        for(int i = 1; i < n; i <<= 1) {
            int w = qpow(qpow(G, mod - 2, mod), (mod - 1) / (i << 1), mod);
            for(int j = 1; j < i; ++j) temp[j] = (ll)temp[j - 1] * w % mod; 
            for(int j = 0; j < n; j += (i << 1)) 
                for(int k = 0, *x = &a[j], *y = &a[j | i], *z = &temp[0], v; k < i; ++k, ++x, ++y, ++z) {
                    v = (ll)(*z) * (*y) % mod; 
                    (*y) = dec(*x, v), (*x) = add(*x, v); 
                }
        } 
        int in = qpow(n, mod - 2, mod); 
        for(int i = 0; i < n; ++i) a[i] = (ll)a[i] * in % mod; 
    }
    inline Poly operator * (Poly a, Poly b) {
        int n = sz(a), m = sz(b), lim = 1; 
        if(!n || !m) return Poly(0); 
        while(lim <= n + m) lim <<= 1; a.resize(lim), b.resize(lim); 
        DFT(a), DFT(b); 
        for(int i = 0; i < lim; ++i) a[i] = (ll)a[i] * b[i] % mod;
        IDFT(a); 
        return a.resize(n + m - 1), a; 
    }
    inline Poly operator + (Poly a, Poly b) {
        int n = a.size(), m = b.size(); n = std :: max(n, m);
        a.resize(n), b.resize(n); 
        for(int i = 0; i < n; ++i) Add(a[i], b[i]); 
        return a; 
    }
    inline Poly operator - (Poly a, Poly b) {
        int n = a.size(), m = b.size(); n = std :: max(n, m); 
        a.resize(n), b.resize(n); 
        for(int i = 0; i < n; ++i) Dec(a[i], b[i]); 
        return a; 
    }
    inline void fit(Poly &a, int m) {
        int n = a.size(); assert(m <= n); 
        for(int i = m; i < n; ++i) a[i] = 0; 
        a.resize(m); 
    }
    inline Poly Inv(const Poly &a, int m = 0) {
        int n = a.size(); if(!n) return Poly(0);  
        if(!a[0]) assert(0); if(!m) m = n; 
        Poly b; b.pb(qpow(a[0], mod - 2, mod)); 
        for(int lim = 1; lim < m; lim <<= 1) {
            int nl = lim << 2; 
            b.resize(nl); Poly na(a.begin(), a.begin() + std :: min(n, nl >> 1)); 
            na.resize(nl); 
            DFT(na), DFT(b); 
            for(int i = 0; i < nl; ++i) b[i] = (ll)b[i] * dec(2, (ll)na[i] * b[i] % mod) % mod; 
            IDFT(b); fit(b, nl >> 1); 
        }
        return b.resize(m), b; 
    }
    inline Poly Integ(Poly a) {
        int n = a.size(); init_inv(n + 1); 
        a.resize(n + 1); 
        for(int i = n; i; --i) a[i] = (ll)inv[i] * a[i - 1] % mod;
        return a[0] = 0, a; 
    }
    inline Poly Der(Poly a) {
        int n = a.size();  if(!n) return Poly(0); 
        for(int i = 0; i < n - 1; ++i) a[i] = (ll)(i + 1) * a[i + 1] % mod;
        return a.resize(n - 1), a; 
    }
    inline Poly Ln(Poly a) {
        int n = a.size(); if(!n) assert(0);
        if(a[0] ^ 1) assert(0); 
        Poly b = Der(a) * Inv(a); b.resize(n - 1); 
        return Integ(b); 
    }
    inline Poly Exp(Poly a) {
        int n = a.size(); if(!n) return {1}; 
        if(a[0]) assert(0); Poly b = {1}; 
        for(int lim = 1; lim < n; lim <<= 1) {
            int nl = lim << 1;
            b.resize(nl); Poly na(a.begin(), a.begin() + std :: min(nl, n)); 
            Add(na[0], 1), b = b * (na - Ln(b)); 
            fit(b, nl);
        }
        return b.resize(n), b; 
    }
    inline Poly Sqrt(Poly a) {
        int n = a.size(); if(!n) return Poly(0); 
        assert(a[0] == 1); Poly b = {1}; 
        for(int lim = 1; lim < n; lim <<= 1) {
            int nl = lim << 1; b.resize(nl); 
            Poly na(a.begin(), a.begin() + std :: min(nl, n)); 
            b = b + (na * Inv(b)); 
            for(int i = 0; i < nl; ++i) b[i] = (ll)b[i] * (mod + 1 >> 1) % mod;
            fit(b, nl); 
        }
        return b.resize(n), b; 
    }
    Poly CQ; 
    inline Poly operator % (Poly a, Poly b) {
        int n = a.size(), m = b.size(); if(n < m) return a; 
        if(!m) assert(0); if(!n) return Poly(0); 
        std :: reverse(all(a)), std :: reverse(all(b)); 
        Poly Q = a * Inv(b, n - m + 1); fit(Q, n - m + 1); 
        std :: reverse(all(Q)); 
        std :: reverse(all(a)), std :: reverse(all(b)); 
        Poly R = a - b * Q; CQ = Q; 
        fit(R, m - 1); 
        return R; 
    }
    inline void init(int p, int l, int r, vector < vector < int > > &G, Poly &a) {
        int m = sz(G); if(p >= m) G.resize(p + 1); 
        if(r - l + 1 <= 128) {
            Poly ret = {1}; 
            for(int i = l; i <= r; ++i) {
                ret.pb(ret.back()); int sz = i - l, w = a[i] ? mod - a[i] : 0; 
                for(int j = sz; ~j; --j) ret[j] = add(j ? ret[j - 1] : 0, (ll)w * ret[j] % mod); 
            }
            return G[p] = ret, void(); 
        }
        int mid = l + r >> 1; 
        init(p << 1, l, mid, G, a), init(p << 1 | 1, mid + 1, r, G, a); 
        G[p] = G[p << 1] * G[p << 1 | 1]; 
    }
    inline void init_2(int p, int l, int r, vector < Poly > &G, Poly &a) {
        int m = sz(G); if(p >= m) G.resize(p + 1); 
        if(l == r) return G[p] = Poly{a[l] ? mod - a[l] : 0, 1}, void();  
        int mid = l + r >> 1; init_2(p << 1, l, mid, G, a), init_2(p << 1 | 1, mid + 1, r, G, a); 
        G[p] = G[p << 1] * G[p << 1 | 1]; 
    }
    inline void solve(int p, int l, int r, Poly f, Poly &an, vector < vector < int > > &G, Poly &a) {
        f = f % G[p]; 
        if(r - l + 1 <= 128) {
            int m = sz(f); 
            for(int i = l; i <= r; ++i) {
                int s = 0; 
                for(int j = 0, bas = 1, x = a[i]; j < m; ++j, bas = (ll)bas * x % mod) Add(s, (ll)bas * f[j] % mod); 
                an[i] = s; 
            }
            return ; 
        }
        int mid = l + r >> 1; 
        solve(p << 1, l, mid, f, an, G, a), solve(p << 1 | 1, mid + 1, r, f, an, G, a); 
    }
    inline vi Multipoint(Poly f, Poly a) {
        int n = sz(f), m = sz(a); 
        vector < vector < int > > G; 
        init(1, 0, m - 1, G, a); vi an(m); 
        solve(1, 0, m - 1, f, an, G, a); 
        return an; 
    }
    inline int Linear_recurrence(Poly f, Poly a, int m) { // module O(klogklogn) 
        int n = sz(f); assert(sz(a) == n); 
        Poly cur, s, mo(n + 1); cur.pb(0), cur.pb(1), s.pb(1); 
        mo[n] = 1; 
        for(int i = 0; i < n; ++i) mo[n - 1 - i] = f[i] ? mod - f[i]: 0; 
        for(; m; m >>= 1) {
            if(m & 1) s = s * cur, s = s % mo;
            cur = cur * cur, cur = cur % mo; 
        } 
        int an = 0; s.resize(n); 
        for(int i = 0; i < n; ++i) Add(an, (ll)s[i] * a[i] % mod); 
        return an; 
    }
    inline int Bostan_Mori(Poly P, Poly Q, int n) {
        if(!sz(P)) return 0; if(!sz(Q)) assert(0); 
        while(n) {
            int m = sz(Q); Poly Q1(m); 
            for(int i = 0; i < m; ++i) if(Q[i]) Q1[i] = (i & 1) ? mod - Q[i] : Q[i]; 
            P = P * Q1, Q = Q * Q1; Poly P1; Q1.clear();  
            for(int i = (n & 1), siz = sz(P); i < siz; i += 2) P1.pb(P[i]); 
            for(int i = 0, siz = sz(Q); i < siz; i += 2) Q1.pb(Q[i]); 
            n >>= 1, P = P1, Q = Q1; 
        }
        if(!sz(P)) return 0; 
        return (ll)P[0] * qpow(Q[0], mod - 2, mod) % mod; 
    }
    inline int Linear_recurrence2(Poly f, Poly a, int n) {
        int k = sz(f); assert(sz(a) == k); 
        if(n < k) return a[n]; 
        Poly Q(k + 1); 
        Q[0] = mod - 1; for(int i = 0; i < k; ++i) Q[i + 1] = f[i]; 
        Poly P = a * Q; fit(P, k);
        return Bostan_Mori(P, Q, n); 
    }
    inline Poly calc_polation(int p, int l, int r, vector < vector < int > > &G, Poly &val, Poly &x, Poly &y) {
        if(r - l + 1 <= 128) {
            Poly ret = {1}; 
            for(int i = l; i <= r; ++i) {
                ret.pb(ret.back()); int sz = i - l, w = x[i] ? mod - x[i] : 0; 
                for(int j = sz; ~j; --j) ret[j] = add(j ? ret[j - 1] : 0, (ll)w * ret[j] % mod); 
            }
            int len = r - l + 1; Poly an(len); 
            for(int i = l; i <= r; ++i) {
                int prd = (ll)y[i] * qpow(val[i], mod - 2, mod) % mod; 
                Poly tmp = ret; 
                for(int j = len; j; --j) if(tmp[j]) {
                    Add(an[j - 1], (ll)tmp[j] * prd % mod); 
                    Add(tmp[j - 1], (ll)tmp[j] * x[i] % mod); 
                }
            }
            return an; 
        }
        if(l == r) return (Poly){(ll)y[l] * qpow(val[l], mod - 2, mod) % mod};  
        int mid = l + r >> 1; 
        return calc_polation(p << 1, l, mid, G, val, x, y) * G[p << 1 | 1] + calc_polation(p << 1 | 1, mid + 1, r, G, val, x, y) * G[p << 1];
    }
    inline Poly Multipolation(Poly x, Poly y) {
        int n = sz(x); assert(sz(y) == n); 
        vector < vector < int > > G; 
        init(1, 0, n - 1, G, x);
        Poly deri = Der(G[1]), val = Multipoint(deri, x); 
        return calc_polation(1, 0, n - 1, G, val, x, y); 
    }
    inline Poly falling_factorial(Poly a, Poly b) {
        int n = a.size(), m = b.size(); if(n == 0 || m == 0) return Poly(0); 
        Poly e(n + m - 1); init_inv(n + m - 1); 
        for(int i = 0; i < n + m - 1; ++i) e[i] = ifac[i]; 
        a = a * e, b = b * e, fit(a, n + m - 1), fit(b, n + m - 1); 
        for(int i = 0; i < n + m - 1; ++i) a[i] = (ll)a[i] * b[i] % mod * fac[i] % mod;
        for(int i = 1; i < n + m - 1; ++i) if(i & 1) e[i] = mod - e[i]; 
        a = a * e, fit(a, n + m - 1); return a; 
     }
     #define vpp std :: pair < Poly, Poly > 
     inline vpp calc_ftn(int l, int r, Poly &a) {
        if(l == r) return vpp(Poly{l ? mod - l : 0, 1}, Poly{a[l]});
        int mid = l + r >> 1;
        vpp fl = calc_ftn(l, mid, a), fr = calc_ftn(mid + 1, r, a); 
        return vpp(fl.first * fr.first, fl.second + fl.first * fr.second); 
     }
     inline Poly fall_to_norm(Poly a) {
        int n = a.size(); 
        vpp c = calc_ftn(0, n - 1, a); 
        return c.second; 
     }
     inline void calc_ntf(int p, int l, int r, vector < Poly > &P, Poly &a, Poly &ans) {
        if(l == r) return ans[l] = a[0], void(); 
        int mid = l + r >> 1; Poly t = a % P[p << 1], u = CQ; 
        calc_ntf(p << 1, l, mid, P, t, ans), calc_ntf(p << 1 | 1, mid + 1, r, P, u, ans); 
     }
     inline Poly norm_to_fall(Poly a) {
        int n = a.size(); vector < Poly > P; 
        Poly I(n); std :: iota(all(I), 0); 
        init_2(1, 0, n - 1, P, I);
        Poly ans(n); 
        calc_ntf(1, 0, n - 1, P, a, ans); return ans;  
     }
     inline Poly calc_str1k(int n) {
        if(!n) return Poly{1}; if(n == 1) return Poly{0, 1}; 
        Poly a = calc_str1k(n >> 1), b = a; int k = n >> 1; 
        for(int i = 0; i <= k; ++i) b[i] = (ll)fac[i] * a[i] % mod; 
        Poly c(k + 1); for(int i = 0, w = 1; i <= k; ++i, w = (ll)w * k % mod) c[i] = (ll)ifac[i] * w % mod; 
        std :: reverse(all(b)), b = b * c; Poly na; 
        for(int i = 0; i <= k; ++i) na.pb((ll)b[k - i] * ifac[i] % mod); 
        a = a * na; 
        if(n & 1) {
            a.pb(a.back()); 
            for(int i = n - 1; ~i; --i) a[i] = add(i ? a[i - 1] : 0, (ll)a[i] * (n - 1) % mod); 
        }
        return a; 
     }
     inline Poly Strling_1_k(int n) {
        init_inv(n + 1); 
        return calc_str1k(n); 
     }
     inline Poly Strling_1_n(int n, int k) {
        Poly c(n + 1); init_inv(std :: max(k, n) + 1); 
        for(int i = 0; i < n; ++i) c[i] = inv[i + 1]; 
        c = Ln(c); for(int i = 0; i <= n; ++i) c[i] = (ll)c[i] * k % mod; 
        c = Exp(c); Poly an(std :: min(n + 1, k)); for(int i = k; i <= n; ++i) an.pb((ll)ifac[k] * c[i - k] % mod * fac[i] % mod); 
        return an; 
    }
    inline Poly Strling_2_k(int n) {
        init_inv(n + 1); Poly a(n + 1), b(n + 1), an; 
        for(int i = 0; i <= n; ++i) a[i] = ifac[i], (i & 1) && (a[i] = mod - a[i]), b[i] = (ll)qpow(i, n, mod) * ifac[i] % mod; 
        an = a * b; return fit(an, n + 1), an; 
    }
    inline Poly Strling_2_n(int n, int k) {
        Poly a; init_inv(std :: max(n, k) + 1); 
        for(int i = 0; i < n; ++i) a.pb(ifac[i + 1]); 
        a = Ln(a); for(int i = 0; i < n; ++i) a[i] = (ll)a[i] * k % mod;
        a = Exp(a); Poly an(std :: min(n + 1, k)); for(int i = k; i <= n; ++i) an.pb((ll)ifac[k] * a[i - k] % mod * fac[i] % mod); 
        return an; 
    }
}

using namespace Polynomials; 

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

namespace Marionette_ {
    int n, m, tp, stk[M], in[M], out[M], cnt[M]; 
    struct nd {
        Poly f; 
        nd(Poly f = Poly()) : f(f) {}
        inline bool operator < (const nd &rhs) const {
            return sz(f) > sz(rhs.f); 
        }
    }; 
    
    inline Poly calc(int k) {
        Poly a(k + 1), b(k + 1); 
        for(int i = 0; i <= k; ++i) {
            a[i] = binom(k + 1, i); if(i & 1) a[i] = mod - a[i]; 
            b[i] = qpow(i + 1, k, mod); 
        }
        a = a * b; 
        return a.resize(k), a; 
    }
    inline void mian() {
        n = read(), m = read(); 
        for(int i = 1, l, r; i <= m; ++i) l = read(), r = read(), in[l] ++, out[r] ++; 
        in[1] ++, out[n] ++; tp = 0; 
        for(int i = 1; i <= n; ++i) {
            for(int j = 0; j < in[i]; ++j) stk[++tp] = 0; 
            stk[tp] ++; 
            for(int j = 0; j < out[i]; ++j) {
                int x = stk[tp --]; 
                if(x >= 2) cnt[x] ++; 
                if(tp) stk[tp] ++; 
            }
        } 
        std :: priority_queue < nd > pq; pq.push(nd({1})); 
        for(int i = 2; i <= n; ++i) if(cnt[i]) {
            Poly f = calc(i); 
            while(cnt[i]) pq.push(nd(f)), cnt[i] --; 
        }
        while(pq.size() > 1) {
            Poly f = pq.top().f; pq.pop();
            Poly g = pq.top().f; pq.pop();
            pq.push(nd(f * g)); 
        } ; 
        Poly ans = pq.top().f; 
        ans.resize(n); 
        for(int i = 0; i < n; ++i) printf("%d ", ans[i]); 
        puts(""); 
        for(int i = 1; i <= n; ++i) in[i] = out[i] = cnt[i] = 0; 
    }
}

int main() {
    init_inv(M - 1); 
    Marionette_ :: mian(); 
    return 0; 
} 