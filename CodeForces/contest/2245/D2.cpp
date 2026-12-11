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

const int big = 100'000'000; 
void solve() {
	int n, m; cin >> n >> m; 
	vector adj(n, vii()) ; 
	vi b(n), s(n); 
	rep(i,0,m) { 
		int o, u, v; cin >> o >> u >> v; 
		u--, v--; 
		adj[u].emplace_back(v, o); 
		adj[v].emplace_back(u, o); 
		if(o == 1) { 
			b[u]++; 
			b[v]++; 
		}else{ 
			s[u]++; 
			s[v]++; 
		}
	}

	vector<bool> vis(n, false); 
	vi ans(n); 
	int cur = big; 
	auto check = [&](int i) -> bool { 
		if(s[i] == 0) { 
			ans[i] = cur--; 
			return vis[i] = true; 
		} 
		if(b[i] == 0) { 
			ans[i] = -(cur--); 
			return vis[i] = true; 
		}
		return false; 
	};

	queue<int> q; 
	rep(i,0,n) if(check(i)) q.push(i); 
	while(sz(q)) { 
		int u = q.front(); q.pop(); 
		for(auto [v, o] : adj[u]) { 
			if(vis[v]) continue; 
			if(o == 1) b[v]--; 
			else s[v]--; 
			if(check(v)) { 
				q.push(v); 
			}
		}
	}

	rep(i,0,n) { 
		if(!vis[i]) { 
			cout << "NO\n"; 
			return; 
		}
	}

	cout << "YES\n"; 
	for(int i : ans) cout << i << " " ; 
	cout << "\n"; 
}

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

	int tt; cin >> tt; 
	while(tt--) solve();
}
