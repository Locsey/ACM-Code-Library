#include <bits/stdc++.h>
#define int long long 

namespace Flow {
    const int M = 205, N = 1e4 + 5;
    const int INF = 0x3f3f3f3f; 
    int n, m, S, T; 
    int cnt = 1, head[M], to[N], nxt[N], cap[N];
    int dis[M], now[M]; 
    inline void add(int x, int y, int z) {
        to[++cnt] = y, nxt[cnt] = head[x], cap[cnt] = z, head[x] = cnt; 
    }
    int c ;
    std :: queue < int > q; 
    inline bool bfs() {
        for(int i = 1; i <= n; ++i) dis[i] = INF;  dis[S] = 0; while(!q.empty()) q.pop(); 
        q.push(S); 
        while(!q.empty()) {
            int x = q.front(); now[x] = head[x]; q.pop(); 
            if(x == T) return 1; 
            for(int i = head[x]; i; i = nxt[i]) {
                int y = to[i]; 
                if(cap[i] && dis[y] == INF) dis[y] = dis[x] + 1, q.push(y); 
            }
        }
        return 0; 
    }
    inline int dfs(int x, int flw) {
        if(x == T) return flw; int s = 0; 
        for(int i = now[x]; i && flw; i = nxt[i]) {
            now[x] = i; if(!cap[i]) continue ; int y = to[i]; 
            if(dis[y] != dis[x] + 1) continue ;
            int z = dfs(y, std :: min(flw, cap[i])); if(!z) dis[y] = INF; 
            flw -= z, cap[i] -= z, cap[i ^ 1] += z, s += z; 
        }
        return s; 
    }
    inline void main() {
        std :: cin >> n >> m >> S >> T; 
        for(int i = 1, x, y, z; i <= m; ++i) std :: cin >> x >> y >> z, add(x, y, z), add(y, x, 0); 
        int ans = 0; while(bfs()) ans += dfs(S, INF); 
        std :: cout << ans << '\n'; 
    }
}

signed main() {
    Flow :: main(); 
    return 0; 
}