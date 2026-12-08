#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for(int i = a; i < (b); ++i)
#define all(x) begin(x), end(x)
#define sz(x) (int)(x).size()
typedef long long ll; 
typedef vector<ll> vl; 
typedef pair<int, int> pii;
typedef vector<int> vi;
typedef vector<vector<int> > vvi;
typedef vector<pii> vii;

vvi go(vvi &adj, int src) { 
    int n = sz(adj); 
    vvi d(n, vi(2, -1)); 
    queue<pii> q; 
    q.emplace(src, 0); 
    d[src][0] = 0; 
    while(sz(q)) { 
        auto [u, p] = q.front(); q.pop(); 
        for(int v : adj[u]) { 
            if(d[v][p ^ 1] == -1) { 
                d[v][p ^ 1] = d[u][p] + 1; 
                q.emplace(v, p ^ 1); 
            }
        }
        if(sz(adj[u]) == 1 && d[u][p ^ 1] == -1) { 
            d[u][p ^ 1] = d[u][p] + 1; 
            q.emplace(u, p ^ 1); 
        }
    }
    return d; 
}

void solve() {
    int n; cin >> n; 
    int a, b; cin >> a >> b; 
    a--, b--; 
    vvi adj(n); 
    rep(i,1,n) { 
        int u, v; cin >> u >> v; 
        u--, v--; 
        adj[u].push_back(v); 
        adj[v].push_back(u); 
    }
    auto d1 = go(adj, a); 
    auto d2 = go(adj, b); 
    int ans = 1 << 28; 
    rep(i,0,n) { 
        if(sz(adj[i]) == 2) continue; 
        rep(it,0,2) ans = min(ans, max(d1[i][it], d2[i][it])); 
    }
    cout << ans << "\n"; 
}


signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

	int tt; cin >> tt; 
	while(tt--) solve();
}
