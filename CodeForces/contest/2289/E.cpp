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

const int N = 400'000 + 10; 
vi adj[N]; 
int dep[N]; 
int n, d; 
set<int> w[N]; 
int ans[N]; 

void dfs(int u) { 
    for(int v : adj[u]) { 
        dep[v] = dep[u] + 1; 
        dfs(v); 
    }
    if(u <= n) { 
        ans[u] = dep[u]; 
        return; 
    } 
    auto &s1 = w[adj[u][0]]; 
    auto &s2 = w[adj[u][1]];

    if(*s1.rbegin() < *s2.rbegin()) swap(s1, s2); 
    while(sz(s1) && *s1.rbegin() - d >= *s2.rbegin()) { 
        ans[*s1.rbegin()] -= dep[u]; 
        s1.erase(*s1.rbegin()); 
    }

    swap(w[u], s1); 
    if(sz(w[u]) < sz(s2)) swap(w[u], s2); 
    for(int i : s2) w[u].insert(i); 
    s2.clear(); 
}

void solve() {
    cin >> n >> d; 
    rep(i,1,n*2+1) adj[i].clear(), w[i].clear(), ans[i] = dep[i] = 0; 
      
    rep(i,n+1,2*n) { 
        int l, r; cin >> l >> r; 
        adj[i].push_back(l); 
        adj[i].push_back(r); 
    }

    rep(i,1,n+1) w[i].insert(i);
    dfs(2 * n - 1); 
    rep(i,1,n+1) cout << ans[i] << " " ; 
    cout << "\n"; 

}


signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

	int tt; cin >> tt; 
	while(tt--) solve();
}
