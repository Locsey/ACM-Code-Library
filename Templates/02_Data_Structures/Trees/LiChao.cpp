#include <bits/stdc++.h>

namespace LiChao { // float version
    typedef long long ll;
    typedef double db;  
    const int V = 39989, V2 = 1e9; 
    const double eps = 1e-7; 
    int lst; 
    struct line {
        db k, b; int id; 
        line(db k = 0, db b = 0, int id = 0) : k(k), b(b), id(id) {} 
        inline db get(int x) {return k * x + b;}
    } ; 
    std :: vector < line > t; 
    inline void byd(int p, int l, int r) {
        if(t.size() <= p) t.resize(p + 1); t[p] = line();
        if(l == r) return ; int mid = l + r >> 1; 
        byd(p << 1, l, mid), byd(p << 1 | 1, mid + 1, r); 
    }
    inline bool cmp(db a, db b) {
        if(a > b - eps) return 1; 
        if(b > a - eps) return -1; 
        return 0; 
    }
    bool O; 
    inline bool cmp(line &a, line &b, int x) {
        O = cmp(a.get(x), b.get(x));
        if(O == 1) return 1; if(O == -1) return 0; 
        return a.id < b.id; 
    }
    inline void ins(int p, int l, int r, line x) {
        int mid = l + r >> 1; if(cmp(x, t[p], mid)) std :: swap(x, t[p]); 
        if(l == r) return ; 
        if(cmp(x, t[p], l)) ins(p << 1, l, mid, x); 
        if(cmp(x, t[p], r)) ins(p << 1 | 1, mid + 1, r, x); 
    }
    inline void ins(int p, int l, int r, int ql, int qr, line &x) {
        if(ql <= l && r <= qr) return ins(p, l, r, x), void(); 
        int mid = l + r >> 1; 
        if(ql <= mid) ins(p << 1, l, mid, ql, qr, x); 
        if(qr > mid) ins(p << 1 | 1, mid + 1, r, ql, qr, x); 
    }
    inline line Q(int p, int l, int r, int x) {
        if(l == r) return t[p]; int mid = l + r >> 1; 
        line u = (x <= mid) ? Q(p << 1, l, mid, x) : Q(p << 1 | 1, mid + 1, r, x); 
        return cmp(u, t[p], x) ? u : t[p]; 
    }
    inline int decode(int x) {return (x + lst - 1) % V2 + 1;}
    inline void mian() {
        int q, tot = 0; 
        std :: cin >> q; 
        byd(1, 1, V); 
        while(q --) {
            int op, x, y, x2, y2; 
            std :: cin >> op; 
            if(!op) {
                std :: cin >> x;
                x = (x + lst - 1) % V + 1; 
                line v = Q(1, 1, V, x); 
                printf("%d\n", lst = v.id); 
            }
            else {
                std :: cin >> x >> y >> x2 >> y2; 
                x = decode(x), y = decode(y);
                x2 = decode(x2), y2 = decode(y2); 
                line v; ++tot; 
                if(x == x2) v = line(0, std :: max(y, y2), tot); 
                else v.k = 1. * (y2 - y) / (x2 - x), v.b = y - v.k * x, v.id = tot; 
                ins(1, 1, V, x, x2, v); 
            }
        }
    }
}

int main() {
    LiChao :: mian();
    return 0; 
}