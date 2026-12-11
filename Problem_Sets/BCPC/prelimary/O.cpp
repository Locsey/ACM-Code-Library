
#include <bits/stdc++.h>
#include <cassert>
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
inline int read() {
    int f = 1, s = 0, ch = getchar();
    while(ch != EOF && !isdigit(ch)) {
        if(ch == '-') f = -f;
        ch = getchar();
    }
    while(ch != EOF && isdigit(ch)) {
        s = (s << 1) + (s << 3) + (ch ^ 48);
        ch = getchar();
    }
    return f * s;
}
const int M = 2e5 + 5, B = 2000, BA = 450;
const int INF = 0x3f3f3f3f;
const int mod = 998244353;
const ll INFLL = 1e18;
const db eps = 1e-8;
namespace Solver {
    int n, m, q, cb, ca;
    struct nd {
        int l, r;
        mutable int v;
        nd(int l = 0, int r = 0, int v = 0) : l(l), r(r), v(v) {}
        inline bool operator < (const nd &rhs) const {
            return l < rhs.l;
        }
    };
    std :: set < nd > s[2];
    struct fenw {
        int c[M], n;
        inline void init(int N) {n = N;for(int i = 1; i <= n; ++i) c[i] = 0;}
        inline void add(int x, int k) {while(x <= n) c[x] += k, x += x & -x;}
        inline int Q(int l, int r) {
            --l; int ans = 0;
            while(l ^ r) {
                if(r > l) ans += c[r], r -= r & -r;
                else ans -= c[l], l -= l & -l;
             }
            return ans;
        }
    } vb, pb;
    struct qry {
        int op, l, r, l2, r2, st, ed;
    } que[M];
    struct event {
        int l, r, v, to1, to2;
    };
    vector < event > e;
    int bel[M], lim[2], a[M], b[M], L[M], R[M];
    int cov[M], bl[M], fl[M], fr[M];
    int aa[M], ans[M];
    inline void pus(int lb) {
        int L = fl[lb], R = fr[lb];
        if(cov[lb]) {
            int x = cov[lb];
            for(int i = L; i <= R; ++i) a[i] = x;
            cov[lb] = 0;
        }
    }
    inline void co(int l, int r, int v) {
        int lb = bl[l], rb = bl[r];
        if(lb == rb) {
            pus(lb);
            for(int i = l; i <= r; ++i) a[i] = v;
            return ;
        }
        pus(lb), pus(rb);
        for(int i = l; i <= fr[lb]; ++i) a[i] = v;
        for(int i = fl[rb]; i <= r; ++i) a[i] = v;
        for(int i = lb + 1; i < rb; ++i) cov[i] = v;
    }
    inline int Qa(int x) {
        int z = bl[x];
        if(cov[z]) return cov[z];
        return a[x];
    }
    #define IT std :: set < nd > :: iterator
    inline IT split(int x, int o) {
        if(x == lim[o] + 1) return s[o].end();
        IT it = s[o].lower_bound(nd(x, x, 0));
        if(it != s[o].end() && it -> l == x) return it;  --it;
        int L = it -> l, R = it -> r, V = it -> v;
        s[o].erase(it), s[o].insert(nd(L, x - 1, V));
        return s[o].insert(nd(x, R, V)).fi;
    }
    inline void cover1(int l, int r, int v) {
        IT itr = split(r + 1, 0), itl = split(l, 0);
        for(IT it = itl; it != itr; ++it) {
            int L = it -> l, R = it -> r, V = it -> v;
            if(v == V) continue ;
            e.pb((event){L, R, V, 0, 0});
        }
        s[0].erase(itl, itr), s[0].insert(nd(l, r, v));
        co(l, r, v);
    }
    inline void cover2(int l, int r, int v) {
        IT itr = split(r + 1, 1), itl = split(l, 1);
        int to2 = Qa(v);
        for(IT it = itl; it != itr; ++it) {
            int ll = it -> l, rr = it -> r, V = it -> v;
            if(V == v) continue ;
            int to1 = Qa(V);
            e.pb((event){ll, rr, V, to1, to2});
        }
        s[1].erase(itl, itr), s[1].insert(nd(l, r, v));
    }
    inline int Q3(int l, int r, int vl, int vr) {
        IT it = --s[1].upper_bound(nd(l, l, 0));
        int S = 0;
        for(; it != s[1].end(); ++it) {
            int L = it -> l, R = it -> r, v = it -> v;
            if(L > r) break ;
            v = Qa(v);
            int c = std :: min(r, R) - std :: max(l, L) + 1;
            if(vl <= v && v <= vr) S += c;
        }
        return S;
    }
    inline void Q(int id, int l, int r, int l2, int r2) {
        int lb = bel[l], rb = bel[r];
        if(l != L[lb]) {
            int rr = std :: min(r, R[lb]);
            ans[id] += Q3(l, rr, l2, r2);
            l = rr + 1;
        }
        if(l <= r && r != R[rb]) {
            int ll = std :: max(l, L[rb]);
            ans[id] += Q3(ll, r, l2, r2);
            r = ll - 1;
        }
        if(l <= r) que[id].l = bel[l], que[id].r = bel[r];
        else que[id].l = 1, que[id].r = 0;
    }
    inline void upd1(int id) {
        int v = que[id].l2, S = 0;
        for(int i = que[id].st; i < que[id].ed; ++i) {
            const event &t = e[i];
            int w = pb.Q(t.l, t.r);
            if(w) vb.add(t.v, -w), S += w;
        }
        if(S) vb.add(v, S);
    }
    inline void upd2(int id, int cl, int cr) {
        int v = que[id].l2, S1 = 0, S2 = 0, to2 = 0;
        int l = que[id].st, r = que[id].ed;
        while(l < r) {
            int mid = (l + r) >> 1;
            if(e[mid].r < cl) l = mid + 1;
            else r = mid;
        }
        for(int i = l; i < que[id].ed; ++i) {
            const event &t = e[i];
            if(t.l > cr) break ;
            int cnt = std :: min(cr, t.r) - std :: max(cl, t.l) + 1;
            if(cnt <= 0) continue ;
            to2 = t.to2;
            if(t.to1 ^ t.to2) vb.add(t.to1, -cnt), S1 += cnt;
            pb.add(t.v, -cnt), S2 += cnt;
        }
        if(S1) vb.add(to2, S1);
        if(S2) pb.add(v, S2);
    }
    inline void Marionette_() {
        n = read(), m = read(), q = read();
        lim[0] = n, lim[1] = m; e.reserve(1e6 + 5);
        for(int i = 1; i <= n; ++i) aa[i] = a[i] = read(), s[0].insert(nd(i, i, a[i]));
        for(int i = 1; i <= m; ++i) b[i] = read(), s[1].insert(nd(i, i, b[i]));
        for(int i = 1; i <= m; ++i) bel[i] = (i - 1) / B + 1; cb = bel[m];
        for(int i = 1; i <= n; ++i) bl[i] = (i - 1) / BA + 1; ca = bl[n];
        for(int i = 1; i <= ca; ++i) fl[i] = fr[i - 1] + 1, fr[i] = std :: min(fl[i] + BA - 1, n);
        for(int i = 1; i <= cb; ++i) L[i] = R[i - 1] + 1, R[i] = std :: min(m, L[i] + B - 1);
        for(int i = 1; i <= q; ++i) {
            int op = read(), l = read(), r = read(), l2 = read(), r2 = 0;
            if(op == 3) r2 = read();
            que[i] = (qry){op, l, r, l2, r2, 0, 0};
            que[i].st = sz(e);
            if(op == 1) cover1(l, r, l2);
            if(op == 2) cover2(l, r, l2);
            if(op == 3) Q(i, l, r, l2, r2);
            que[i].ed = sz(e);
        }
        s[0].clear(), s[1].clear();
        for(int k = 1; k <= cb; ++k) {
            int cl = L[k], cr = R[k];
            vb.init(M - 5), pb.init(n);
            for(int i = cl; i <= cr; ++i) {
                vb.add(aa[b[i]], 1), pb.add(b[i], 1);
            }
            for(int i = 1; i <= q; ++i) {
                const qry &t = que[i];
                if(t.op == 1) upd1(i);
                if(t.op == 2 && t.l <= cr && cl <= t.r) upd2(i, cl, cr);
                if(t.op == 3 && t.l <= k && k <= t.r)
                    ans[i] += vb.Q(t.l2, t.r2);
            }
        }
        for(int i = 1; i <= q; ++i)
            if(que[i].op == 3) printf("%d\n", ans[i]);
    }
    inline void mian() {
        int t = 1;
        // t = read();
        while(t--) Marionette_();
    }
}
int main() {
    #ifdef LOCAL_DEBUG
    // freopen("in.txt", "r", stdin);
    // freopen("out.txt", "w", stdout);
    #endif
    Solver::mian();
    return 0;
}
