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

struct Dinic {
	struct Edge {
		int to, rev;
		ll c, oc;
		ll flow() { return max(oc - c, 0LL); } // if you need flows
	};
	vi lvl, ptr, q;
	vector<vector<Edge>> adj;
	Dinic(int n) : lvl(n), ptr(n), q(n), adj(n) {}
	void addEdge(int a, int b, ll c, ll rcap = 0) {
		adj[a].push_back({b, sz(adj[b]), c, c});
		adj[b].push_back({a, sz(adj[a]) - 1, rcap, rcap});
	}
	ll dfs(int v, int t, ll f) {
		if (v == t || !f) return f;
		for (int& i = ptr[v]; i < sz(adj[v]); i++) {
			Edge& e = adj[v][i];
			if (lvl[e.to] == lvl[v] + 1)
				if (ll p = dfs(e.to, t, min(f, e.c))) {
					e.c -= p, adj[e.to][e.rev].c += p;
					return p;
				}
		}
		return 0;
	}
	ll calc(int s, int t) {
		ll flow = 0; q[0] = s;
		rep(L,0,31) do { // 'int L=30' maybe faster for random data
			lvl = ptr = vi(sz(q));
			int qi = 0, qe = lvl[s] = 1;
			while (qi < qe && !lvl[t]) {
				int v = q[qi++];
				for (Edge e : adj[v])
					if (!lvl[e.to] && e.c >> (30 - L))
						q[qe++] = e.to, lvl[e.to] = lvl[v] + 1;
			}
			while (ll p = dfs(s, t, LLONG_MAX)) flow += p;
		} while (lvl[t]);
		return flow;
	}
	bool leftOfMinCut(int a) { return lvl[a] != 0; }
};


signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

    int n, m; cin >> n >> m; 
    vector<string> g(n); 
    rep(i,0,n) cin >> g[i]; 

    vvi id(n, vi(m)); 
    int cur_id = 0; 
    rep(i,0,n) { 
        rep(j,0,m) { 
            if(g[i][j] == '#') continue; 
            if(j == 0 || (g[i][j - 1] == '#')) { 
                id[i][j] = ++cur_id; 
            }else{ 
                id[i][j] = id[i][j - 1]; 
            }
        }
    }

    vi val(cur_id + 1); 
    rep(i,0,n) rep(j,0,m) { 
        if(id[i][j]) { 
            val[id[i][j]] += (g[i][j] == '+' ? 1 : -1); 
        }
    }

    set<pii> eds; 
    rep(i,0,n-1) { 
        rep(j,0,m) { 
            if(g[i][j] != '#' && g[i + 1][j] != '#') { 
                eds.emplace(id[i][j], id[i + 1][j]); 
            }
        }
    }


    Dinic solver(cur_id + 2); 
    int src = 0, sink = cur_id + 1, total = 0; 
    rep(i,1,cur_id + 1) { 
        if(val[i] <= 0) { 
            total += -val[i]; 
            solver.addEdge(src, i, -val[i]); 
        }else{ 
            solver.addEdge(i, sink, val[i]); 
        }
    }

    const int inf = 1 << 25; 
    for(auto [u, v] : eds) solver.addEdge(u, v, inf); 
    
    int have = accumulate(all(val), 0); 
    cout << have + (total - solver.calc(src, sink)) << "\n"; 
}
