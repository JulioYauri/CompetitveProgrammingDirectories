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

const int N = 200'000 + 10; 
vi adj[N]; 
int tin[N], tout[N], par[N], dep[N]; 
int timer = 0; 
void dfs(int u, int p = -1) {
    tin[u] = ++timer;  
    for(int v : adj[u]) { 
        if(v == p) continue; 
        dep[v] = dep[u] + 1; 
        par[v] = u; 
        dfs(v, u); 
    }
    tout[u] = timer; 
}

bool anc(int u, int v) { return tin[u] <= tin[v] && tout[v] <= tout[u] ; }

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

    int n, m; cin >> n >> m; 
    rep(i,1,n) { 
        int u, v; cin >> u >> v; 
        adj[u].push_back(v); 
        adj[v].push_back(u); 
    }

    dfs(1); 
    while(m--) { 
        int t; cin >> t; 
        vi v(t); 
        rep(i,0,t) { 
            int x; cin >> x; 
            x = (x == 1 ? 1 : par[x]); 
            v[i] = x; 
        }

        sort(all(v), [&](int u, int v) { return dep[u] < dep[v]; }); 
        bool ok = true; 
        rep(i,1,t) { 
            if(!anc(v[i - 1], v[i])) { 
                ok = false; 
                break ;
            }
        }
        cout << (ok ? "YES\n" : "NO\n"); 
    }

}
